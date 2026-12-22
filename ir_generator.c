#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ir_generator.h"

/* ---------------------------------------------------------------------
 *  IR lists (head + tail)
 * ------------------------------------------------------------------- */
typedef struct { Instruction *head, *tail; } IRList;

static IRList global_list = { NULL, NULL };
static IRList main_list   = { NULL, NULL };
static IRList other_list  = { NULL, NULL };

Instruction *global_declarations_head = NULL;
Instruction *main_ir_head = NULL;
Instruction *other_funcs_ir_head = NULL;

static IRList *current_list = &global_list;
static int is_in_main_function = 0;

/* class context (methods get the receiver as ARG0) and the names that are
   local to the function being generated (to tell a field from a local) */
static Scope *cur_class_cs = NULL;
static int    method_ctx = 0;
static int    fun_depth_ir = 0;
static const char *locals[512];
static int    nlocals = 0;

static void add_local(const char *n) { if (n && nlocals < 512) locals[nlocals++] = n; }
static int  is_local(const char *n) {
    for (int i = 0; i < nlocals; i++) if (strcmp(locals[i], n) == 0) return 1;
    return 0;
}

static int temp_counter  = 0;
static int label_counter = 0;

/* ---------------------------------------------------------------------
 *  String pool: كل النصوص تتحرر مرة وحدة => لا double free
 * ------------------------------------------------------------------- */
static char **str_pool = NULL;
static size_t pool_count = 0, pool_cap = 0;

static char *ir_strdup(const char *s) {
    if (!s) s = "";
    size_t len = strlen(s) + 1;
    char *copy = (char *)malloc(len);
    if (!copy) { fprintf(stderr, "Out of memory (IR string).\n"); exit(1); }
    memcpy(copy, s, len);

    if (pool_count == pool_cap) {
        pool_cap = pool_cap ? pool_cap * 2 : 128;
        char **np = (char **)realloc(str_pool, pool_cap * sizeof(char *));
        if (!np) { fprintf(stderr, "Out of memory (IR pool).\n"); exit(1); }
        str_pool = np;
    }
    str_pool[pool_count++] = copy;
    return copy;
}

static void free_string_pool(void) {
    for (size_t i = 0; i < pool_count; i++) free(str_pool[i]);
    free(str_pool);
    str_pool = NULL;
    pool_count = pool_cap = 0;
}

/* ---------------------------------------------------------------------
 *  Operand constructors
 * ------------------------------------------------------------------- */
static Operand op_none(void)  { Operand o; o.type = OP_NONE; o.val.int_val = 0; return o; }
static Operand op_null(void)  { Operand o; o.type = OP_NULL_CONST; o.val.int_val = 0; return o; }
static Operand op_int(long long v)  { Operand o; o.type = OP_INT_CONST; o.val.int_val = v; return o; }
static Operand op_float(double v)   { Operand o; o.type = OP_FLOAT_CONST; o.val.float_val = v; return o; }
static Operand op_bool(int v)       { Operand o; o.type = OP_BOOL_CONST; o.val.int_val = v ? 1 : 0; return o; }
static Operand op_string(const char *s) { Operand o; o.type = OP_STRING_LITERAL; o.val.name = ir_strdup(s); return o; }
static Operand op_ident(const char *s)  { Operand o; o.type = OP_IDENTIFIER; o.val.name = ir_strdup(s); return o; }
static Operand op_type(const char *s)   { Operand o; o.type = OP_TYPE; o.val.name = ir_strdup(s); return o; }

static Operand op_temp(void) {
    char buf[32];
    snprintf(buf, sizeof buf, "t%d", temp_counter++);
    Operand o; o.type = OP_TEMPORARY; o.val.name = ir_strdup(buf);
    return o;
}

static Operand op_label(void) {
    char buf[32];
    snprintf(buf, sizeof buf, "L%d", label_counter++);
    Operand o; o.type = OP_LABEL; o.val.name = ir_strdup(buf);
    return o;
}

static Operand op_label_named(const char *s) {
    Operand o; o.type = OP_LABEL; o.val.name = ir_strdup(s);
    return o;
}

/* ---------------------------------------------------------------------
 *  Emit
 * ------------------------------------------------------------------- */
static void emit(OpCode opcode, Operand result, Operand arg1, Operand arg2) {
    Instruction *instr = (Instruction *)malloc(sizeof(Instruction));
    if (!instr) { fprintf(stderr, "Out of memory for IR instruction.\n"); exit(1); }
    instr->opcode = opcode;
    instr->result = result;
    instr->arg1 = arg1;
    instr->arg2 = arg2;
    instr->next = NULL;

    if (!current_list->head) current_list->head = current_list->tail = instr;
    else { current_list->tail->next = instr; current_list->tail = instr; }

    /* حدّثي الـ heads العامة */
    global_declarations_head = global_list.head;
    main_ir_head             = main_list.head;
    other_funcs_ir_head      = other_list.head;
}

static void emit_label(Operand l) { emit(IR_LABEL, l, op_none(), op_none()); }
static void emit_goto(Operand l)  { emit(IR_GOTO, l, op_none(), op_none()); }
static void emit_assign(Operand dst, Operand src) { emit(IR_ASSIGN, dst, src, op_none()); }

/* ---------------------------------------------------------------------
 *  Loop label stacks (يدعم nested loops)
 * ------------------------------------------------------------------- */
#define MAX_LOOP_DEPTH 256
static Operand break_stack[MAX_LOOP_DEPTH];
static Operand continue_stack[MAX_LOOP_DEPTH];
static int loop_depth = 0;

static void push_loop(Operand brk, Operand cont) {
    if (loop_depth >= MAX_LOOP_DEPTH) { fprintf(stderr, "Loop nesting too deep.\n"); exit(1); }
    break_stack[loop_depth] = brk;
    continue_stack[loop_depth] = cont;
    loop_depth++;
}
static void pop_loop(void) { if (loop_depth > 0) loop_depth--; }

/* ---------------------------------------------------------------------
 *  Printing
 * ------------------------------------------------------------------- */
static void print_operand(FILE *fp, Operand op) {
    switch (op.type) {
        case OP_NONE: break;
        case OP_INT_CONST:      fprintf(fp, "%lld", op.val.int_val); break;
        case OP_FLOAT_CONST:    fprintf(fp, "%g", op.val.float_val); break;
        case OP_STRING_LITERAL: fprintf(fp, "\"%s\"", op.val.name ? op.val.name : ""); break;
        case OP_BOOL_CONST:     fprintf(fp, "%s", op.val.int_val ? "true" : "false"); break;
        case OP_NULL_CONST:     fprintf(fp, "0"); break;     /* the interpreter has no null: use 0 */
        case OP_IDENTIFIER:
        case OP_TEMPORARY:
        case OP_LABEL:
        case OP_TYPE:           fprintf(fp, "%s", op.val.name ? op.val.name : "?"); break;
    }
}

static const char *opcode_name(OpCode c) {
    switch (c) {
        case IR_ADD: return "ADD";       case IR_SUB: return "SUB";
        case IR_MUL: return "MUL";       case IR_DIV: return "DIV";
        case IR_MOD: return "MOD";       case IR_EQ:  return "EQ";
        case IR_NE:  return "NE";        case IR_LT:  return "LT";
        case IR_GT:  return "GT";        case IR_LE:  return "LE";
        case IR_GE:  return "GE";        case IR_RANGE: return "RANGE";
        case IR_IN:  return "IN";        case IR_NOT_IN: return "NOT_IN";
        case IR_IS:  return "IS";        case IR_NOT_IS: return "NOT_IS";
        case IR_AS:  return "AS";        case IR_AS_SAFE: return "AS_SAFE";
        case IR_NOT_NULL: return "NOT_NULL";
        case IR_UNARY_MINUS: return "UMINUS";
        case IR_UNARY_PLUS:  return "UPLUS";
        case IR_NOT: return "NOT";
        case IR_ASSIGN: return "ASSIGN";
        case IR_ALLOC_OBJ: return "ALLOC_HEAP";
        case IR_MEMBER_LOAD: return "MEMBER_LOAD";
        case IR_MEMBER_STORE: return "MEMBER_STORE";
        case IR_INDEX_LOAD: return "INDEX_LOAD";
        case IR_INDEX_STORE: return "INDEX_STORE";
        default: return "???";
    }
}

static void print_label_name(FILE *fp, Operand l) {
    if (l.type == OP_LABEL && l.val.name) fprintf(fp, "%s", l.val.name);
    else fprintf(fp, "<invalid-label>");
}

static void print_ir_list(FILE *fp, Instruction *head) {
    for (Instruction *c = head; c; c = c->next) {
        switch (c->opcode) {
            case IR_HALT:  fprintf(fp, "\tHALT\n"); break;
            case IR_NOP:   fprintf(fp, "\tNOP\n"); break;
            case IR_LABEL:
                print_label_name(fp, c->result);
                fprintf(fp, ":\n");
                break;
            case IR_GOTO:
                fprintf(fp, "\tJUMP ");
                print_label_name(fp, c->result);
                fprintf(fp, "\n");
                break;
            case IR_IF_FALSE_GOTO:
            case IR_IF_TRUE_GOTO:
                fprintf(fp, "\t%s ", c->opcode == IR_IF_FALSE_GOTO ? "JUMPF" : "JUMPT");
                print_label_name(fp, c->result);
                fprintf(fp, ", ");
                print_operand(fp, c->arg1);
                fprintf(fp, "\n");
                break;
            case IR_CALL:
                fprintf(fp, "\tCALL ");
                print_operand(fp, c->arg1);
                fprintf(fp, ", %lld, ", c->arg2.val.int_val);
                print_operand(fp, c->result);
                fprintf(fp, "\n");
                break;
            case IR_PARAM:
                fprintf(fp, "\tPARAM ");
                print_operand(fp, c->arg1);
                fprintf(fp, "\n");
                break;
            case IR_PRINT:
                fprintf(fp, "\tPRINT ");
                print_operand(fp, c->arg1);
                fprintf(fp, "\n");
                break;
            case IR_THROW:
                fprintf(fp, "\tTHROW ");
                print_operand(fp, c->arg1);
                fprintf(fp, "\n");
                break;
            case IR_RETURN:
                fprintf(fp, "\tRETURN");
                if (c->arg1.type != OP_NONE) { fprintf(fp, " "); print_operand(fp, c->arg1); }
                fprintf(fp, "\n");
                break;
            /* two-operand forms: result, arg1 */
            case IR_ASSIGN: case IR_UNARY_MINUS: case IR_UNARY_PLUS:
            case IR_NOT: case IR_NOT_NULL: case IR_ALLOC_OBJ:
                fprintf(fp, "\t%s ", opcode_name(c->opcode));
                print_operand(fp, c->result);
                fprintf(fp, ", ");
                print_operand(fp, c->arg1);
                fprintf(fp, "\n");
                break;
            /* three-operand forms */
            default:
                fprintf(fp, "\t%s ", opcode_name(c->opcode));
                print_operand(fp, c->result);
                fprintf(fp, ", ");
                print_operand(fp, c->arg1);
                fprintf(fp, ", ");
                print_operand(fp, c->arg2);
                fprintf(fp, "\n");
                break;
        }
    }
}

void print_ir_to_file(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) { perror("Could not open 3AC output file"); return; }
    fprintf(fp, "# --- GLOBAL DECLARATIONS ---\n");
    print_ir_list(fp, global_list.head);
    fprintf(fp, "\n# --- MAIN FUNCTION ---\n");
    if (!main_list.head) fprintf(fp, "# (no 'fun main' in this file)\n");
    print_ir_list(fp, main_list.head);
    fprintf(fp, "\n# --- OTHER FUNCTIONS ---\n");
    print_ir_list(fp, other_list.head);
    fclose(fp);
}

void print_ir_to_stdout(void) {
    printf("\n================ 3-Address Code (IR) ================\n");
    printf("# --- GLOBAL DECLARATIONS ---\n");
    print_ir_list(stdout, global_list.head);
    printf("\n# --- MAIN FUNCTION ---\n");
    if (!main_list.head) printf("# (no 'fun main' in this file)\n");
    print_ir_list(stdout, main_list.head);
    printf("\n# --- OTHER FUNCTIONS ---\n");
    print_ir_list(stdout, other_list.head);
}

/* ---------------------------------------------------------------------
 *  Cleanup (instructions فقط؛ النصوص تتحرر من الـ pool)
 * ------------------------------------------------------------------- */
static void free_instr_list(Instruction *head) {
    while (head) {
        Instruction *t = head;
        head = head->next;
        free(t);
    }
}

void free_ir_lists(void) {
    free_instr_list(global_list.head);
    free_instr_list(main_list.head);
    free_instr_list(other_list.head);
    global_list.head = global_list.tail = NULL;
    main_list.head   = main_list.tail   = NULL;
    other_list.head  = other_list.tail  = NULL;
    global_declarations_head = main_ir_head = other_funcs_ir_head = NULL;
    free_string_pool();
    temp_counter = label_counter = 0;
    loop_depth = 0;
    current_list = &global_list;
    is_in_main_function = 0;
    cur_class_cs = NULL; method_ctx = 0; fun_depth_ir = 0; nlocals = 0;
}

/* ---------------------------------------------------------------------
 *  Peephole optimizer (آمن):
 *   - ASSIGN x, x           -> حذف
 *   - NOP                   -> حذف
 *   - JUMP L ; L:           -> حذف الـ JUMP
 * ------------------------------------------------------------------- */
static int operands_equal(Operand a, Operand b) {
    if (a.type != b.type) return 0;
    switch (a.type) {
        case OP_INT_CONST: case OP_BOOL_CONST: return a.val.int_val == b.val.int_val;
        case OP_FLOAT_CONST: return a.val.float_val == b.val.float_val;
        case OP_IDENTIFIER: case OP_TEMPORARY: case OP_LABEL: case OP_TYPE:
            return strcmp(a.val.name, b.val.name) == 0;
        case OP_NONE: case OP_NULL_CONST: return 1;
        default: return 0;
    }
}

Instruction *optimize_ir(Instruction *head) {
    Instruction *prev = NULL, *cur = head;
    while (cur) {
        int remove = 0;
        if (cur->opcode == IR_NOP) remove = 1;
        else if (cur->opcode == IR_ASSIGN && operands_equal(cur->result, cur->arg1)) remove = 1;
        else if (cur->opcode == IR_GOTO && cur->next && cur->next->opcode == IR_LABEL &&
                 operands_equal(cur->result, cur->next->result)) remove = 1;

        if (remove) {
            Instruction *dead = cur;
            cur = cur->next;
            if (prev) prev->next = cur; else head = cur;
            free(dead);
        } else {
            prev = cur;
            cur = cur->next;
        }
    }
    return head;
}

/* يطبق الـ optimizer ويعيد ضبط الـ tails */
static void optimize_list(IRList *l) {
    l->head = optimize_ir(l->head);
    l->tail = l->head;
    while (l->tail && l->tail->next) l->tail = l->tail->next;
}

void optimize_all_ir(void) {
    optimize_list(&global_list);
    optimize_list(&main_list);
    optimize_list(&other_list);
    global_declarations_head = global_list.head;
    main_ir_head             = main_list.head;
    other_funcs_ir_head      = other_list.head;
}

/* ---------------------------------------------------------------------
 *  Helpers لتوليد الـ IR
 * ------------------------------------------------------------------- */
static OpCode compound_opcode(const char *name) {
    if (!name) return IR_NOP;
    if (strcmp(name, "+=") == 0) return IR_ADD;
    if (strcmp(name, "-=") == 0) return IR_SUB;
    if (strcmp(name, "*=") == 0) return IR_MUL;
    if (strcmp(name, "/=") == 0) return IR_DIV;
    if (strcmp(name, "%=") == 0) return IR_MOD;
    return IR_NOP;  /* "=" */
}

static OpCode binary_opcode(const char *op) {
    if (!op) return IR_NOP;
    if (!strcmp(op, "+"))   return IR_ADD;
    if (!strcmp(op, "-"))   return IR_SUB;
    if (!strcmp(op, "*"))   return IR_MUL;
    if (!strcmp(op, "/"))   return IR_DIV;
    if (!strcmp(op, "%"))   return IR_MOD;
    if (!strcmp(op, "=="))  return IR_EQ;
    if (!strcmp(op, "!="))  return IR_NE;
    if (!strcmp(op, "<"))   return IR_LT;
    if (!strcmp(op, ">"))   return IR_GT;
    if (!strcmp(op, "<="))  return IR_LE;
    if (!strcmp(op, ">="))  return IR_GE;
    if (!strcmp(op, ".."))  return IR_RANGE;
    if (!strcmp(op, "in"))  return IR_IN;
    if (!strcmp(op, "!in")) return IR_NOT_IN;
    if (!strcmp(op, "is"))  return IR_IS;
    if (!strcmp(op, "!is")) return IR_NOT_IS;
    if (!strcmp(op, "as"))  return IR_AS;
    if (!strcmp(op, "as?")) return IR_AS_SAFE;
    return IR_NOP;
}

static int is_type_op(OpCode c) {
    return c == IR_IS || c == IR_NOT_IS || c == IR_AS || c == IR_AS_SAFE;
}

/* x && y  /  x || y  (lazy, حسب الـ spec) */
static Operand gen_short_circuit(ASTNode *node, int is_and) {
    Operand res = op_temp();
    Operand end = op_label();

    Operand lhs = Generate_IR(node->children[0]);
    emit_assign(res, lhs);
    emit(is_and ? IR_IF_FALSE_GOTO : IR_IF_TRUE_GOTO, end, res, op_none());

    Operand rhs = Generate_IR(node->children[1]);
    emit_assign(res, rhs);
    emit_label(end);
    return res;
}

/* x ?: y  (الطرف الأيمن يتقيّم بس لو الأيسر null) */
static Operand gen_elvis(ASTNode *node) {
    Operand res = op_temp();
    Operand end = op_label();

    Operand lhs = Generate_IR(node->children[0]);
    emit_assign(res, lhs);

    Operand is_null = op_temp();
    emit(IR_EQ, is_null, res, op_null());
    emit(IR_IF_FALSE_GOTO, end, is_null, op_none());

    Operand rhs = Generate_IR(node->children[1]);
    emit_assign(res, rhs);
    emit_label(end);
    return res;
}

static void gen_for_range(ASTNode *node, ASTNode *range);

/* for (v in C) body  ==>  it = C.iterator(); while (it.hasNext()) { v = it.next(); body }
   الافتراض: node->name = اسم المتغير، children[0] = الـ iterable، children[1] = الـ body */
static void gen_for(ASTNode *node) {
    if (node->child_count > 0 && node->children[0]->type == NODE_BINARY_EXPR &&
        node->children[0]->name && strcmp(node->children[0]->name, "..") == 0 &&
        node->children[0]->child_count >= 2) {
        gen_for_range(node, node->children[0]);
        return;
    }
    fprintf(stderr, "IR warning: 'for' over a non-range iterable needs iterator support (not in the 3AC interpreter).\n");
    Operand lbl_cond = op_label();
    Operand lbl_end  = op_label();

    add_local(node->name);
    Operand var_op = op_ident(node->name ? node->name : "_it");
    Operand iterable = node->child_count > 0 ? Generate_IR(node->children[0]) : op_none();

    Operand iter = op_temp();
    emit(IR_PARAM, op_none(), iterable, op_none());
    emit(IR_CALL, iter, op_ident("iterator"), op_int(1));

    push_loop(lbl_end, lbl_cond);

    emit_label(lbl_cond);
    Operand has_next = op_temp();
    emit(IR_PARAM, op_none(), iter, op_none());
    emit(IR_CALL, has_next, op_ident("hasNext"), op_int(1));
    emit(IR_IF_FALSE_GOTO, lbl_end, has_next, op_none());

    Operand nxt = op_temp();
    emit(IR_PARAM, op_none(), iter, op_none());
    emit(IR_CALL, nxt, op_ident("next"), op_int(1));
    emit_assign(var_op, nxt);

    if (node->child_count > 1) Generate_IR(node->children[1]);

    emit_goto(lbl_cond);
    emit_label(lbl_end);

    pop_loop();
}

/* ---- class layout (objects live on the heap: field i = cell i) ---- */
static Scope *global_scope_of(void) {
    Scope *g = current_scope();
    while (g && g->kind != SCOPE_GLOBAL && g->parent) g = g->parent;
    return g;
}

static int class_field_count(Scope *cs) {
    int n = 0;
    for (Symbol *s = cs->head; s; s = s->next)
        if (s->kind == SYM_VAL || s->kind == SYM_VAR) n++;
    return n;
}

static int find_field_in(Scope *sc, const char *name) {
    for (Scope *c = sc->first_child; c; c = c->next_sibling) {
        if (c->kind == SCOPE_CLASS) {
            int idx = 0;
            for (Symbol *s = c->head; s; s = s->next) {
                if (s->kind != SYM_VAL && s->kind != SYM_VAR) continue;
                if (strcmp(s->name, name) == 0) return idx;
                idx++;
            }
        }
        int r = find_field_in(c, name);
        if (r >= 0) return r;
    }
    return -1;
}

static int field_index(const char *name) {
    Scope *g = global_scope_of();
    return (g && name) ? find_field_in(g, name) : -1;
}

/* body scope of any class / object / interface named `name` */
static Scope *class_scope_of(const char *name) {
    Symbol *c = name ? lookup_symbol(name) : NULL;
    if (!c || !c->scope || c->scope->kind == SCOPE_BUILTIN) return NULL;
    if (c->kind != SYM_CLASS && c->kind != SYM_OBJECT && c->kind != SYM_INTERFACE) return NULL;
    for (Scope *s = c->scope->first_child; s; s = s->next_sibling) {
        if (s->kind == SCOPE_CLASS && strcmp(s->name, name) == 0) return s;
        if (s->kind == SCOPE_CTOR && strcmp(s->name, name) == 0)      /* class body is inside the ctor scope */
            for (Scope *t = s->first_child; t; t = t->next_sibling)
                if (t->kind == SCOPE_CLASS && strcmp(t->name, name) == 0) return t;
    }
    return NULL;
}

static int field_index_in(Scope *cs, const char *name) {
    int idx = 0;
    for (Symbol *s = cs ? cs->head : NULL; s; s = s->next) {
        if (s->kind != SYM_VAL && s->kind != SYM_VAR) continue;
        if (strcmp(s->name, name) == 0) return idx;
        idx++;
    }
    return -1;
}

static int is_method_of(Scope *cs, const char *name) {
    for (Symbol *s = cs ? cs->head : NULL; s; s = s->next)
        if (s->kind == SYM_FUNCTION && strcmp(s->name, name) == 0) return 1;
    return 0;
}

/* inside a method: an identifier that is not local but is a field of the class means this.field */
static int implicit_field(ASTNode *id) {
    if (!method_ctx || !cur_class_cs || !id || id->type != NODE_IDENT_EXPR || !id->name) return -1;
    if (is_local(id->name)) return -1;
    return field_index_in(cur_class_cs, id->name);
}

/* write `val` back to the target of ++ / -- (a field needs a store, a variable an assign) */
static void assign_back(ASTNode *target_node, Operand target, Operand val) {
    int idx = implicit_field(target_node);
    if (idx >= 0) emit(IR_INDEX_STORE, op_ident("this"), op_int(idx), val);
    else          emit_assign(target, val);
}

/* user class named `name`? returns its body scope (else NULL) */
static Scope *user_class_scope(const char *name) {
    Symbol *c = name ? lookup_symbol(name) : NULL;
    if (!c || c->kind != SYM_CLASS || !c->scope || c->scope->kind == SCOPE_BUILTIN) return NULL;
    for (Scope *s = c->scope->first_child; s; s = s->next_sibling) {
        if (s->kind == SCOPE_CLASS && strcmp(s->name, name) == 0) return s;
        if (s->kind == SCOPE_CTOR && strcmp(s->name, name) == 0)      /* class body is inside the ctor scope */
            for (Scope *t = s->first_child; t; t = t->next_sibling)
                if (t->kind == SCOPE_CLASS && strcmp(t->name, name) == 0) return t;
    }
    return NULL;
}

static void emit_member_load(Operand res, Operand obj, const char *name) {
    int idx = field_index(name);
    if (idx >= 0) emit(IR_INDEX_LOAD, res, obj, op_int(idx));
    else {
        fprintf(stderr, "IR warning: member '%s' is not a field of a user class (unsupported by the 3AC interpreter).\n", name);
        emit(IR_MEMBER_LOAD, res, obj, op_ident(name));
    }
}

static void emit_member_store(Operand obj, const char *name, Operand val) {
    int idx = field_index(name);
    if (idx >= 0) emit(IR_INDEX_STORE, obj, op_int(idx), val);
    else {
        fprintf(stderr, "IR warning: member '%s' is not a field of a user class (unsupported by the 3AC interpreter).\n", name);
        emit(IR_MEMBER_STORE, obj, op_ident(name), val);
    }
}

/* for (i in a..b) is lowered to a counting loop (the interpreter has no iterators) */
static void gen_for_range(ASTNode *node, ASTNode *range) {
    Operand lbl_cond = op_label(), lbl_inc = op_label(), lbl_end = op_label();
    add_local(node->name);
    Operand var_op = op_ident(node->name ? node->name : "_it");

    Operand lo = Generate_IR(range->children[0]);
    Operand hi_v = Generate_IR(range->children[1]);
    Operand hi = op_temp();
    emit_assign(hi, hi_v);                       /* upper bound evaluated once */
    emit_assign(var_op, lo);

    push_loop(lbl_end, lbl_inc);
    emit_label(lbl_cond);
    Operand ok = op_temp();
    emit(IR_LE, ok, var_op, hi);
    emit(IR_IF_FALSE_GOTO, lbl_end, ok, op_none());
    if (node->child_count > 1) Generate_IR(node->children[1]);
    emit_label(lbl_inc);                         /* `continue` lands here */
    Operand nxt = op_temp();
    emit(IR_ADD, nxt, var_op, op_int(1));
    emit_assign(var_op, nxt);
    emit_goto(lbl_cond);
    emit_label(lbl_end);
    pop_loop();
}

/* do { body } while (cond)  : the body always runs once; continue jumps to the test */
static void gen_do_while(ASTNode *node) {
    if (node->child_count < 2) return;
    Operand lbl_body = op_label();
    Operand lbl_cond = op_label();
    Operand lbl_end  = op_label();
    push_loop(lbl_end, lbl_cond);

    emit_label(lbl_body);
    Generate_IR(node->children[0]);
    emit_label(lbl_cond);
    Operand cond = Generate_IR(node->children[1]);
    emit(IR_IF_TRUE_GOTO, lbl_body, cond, op_none());
    emit_label(lbl_end);

    pop_loop();
}

/* the parser encodes  when  as NODE_IF_STMT named "when":
 *   children = [subject]?  +  STMT_LIST of entries
 *   entry    = BLOCK{ ARG_LIST(conditions), body }  |  BLOCK named "else"{ body }
 * with a subject each condition means  subject == cond,
 * without a subject each condition is a Boolean expression. */
static Operand gen_when(ASTNode *node) {
    ASTNode *subject = NULL, *entries = NULL;
    if (node->child_count >= 2) { subject = node->children[0]; entries = node->children[1]; }
    else if (node->child_count == 1) entries = node->children[0];

    Operand res = op_temp();
    Operand end = op_label();
    emit_assign(res, op_null());

    Operand subj = op_none();
    if (subject) {                                   /* evaluate the subject once */
        Operand v = Generate_IR(subject);
        subj = op_temp();
        emit_assign(subj, v);
    }

    for (size_t i = 0; entries && i < entries->child_count; i++) {
        ASTNode *e = entries->children[i];

        if (e->name && strcmp(e->name, "else") == 0) {
            if (e->child_count > 0) {
                Operand v = Generate_IR(e->children[0]);
                if (v.type != OP_NONE) emit_assign(res, v);
            }
            emit_goto(end);
            continue;
        }

        Operand body_lbl = op_label();
        Operand next_lbl = op_label();
        ASTNode *conds = e->child_count > 0 ? e->children[0] : NULL;
        ASTNode *body  = e->child_count > 1 ? e->children[1] : NULL;

        for (size_t k = 0; conds && k < conds->child_count; k++) {
            Operand cv = Generate_IR(conds->children[k]);
            if (subject) {
                Operand t = op_temp();
                emit(IR_EQ, t, subj, cv);
                cv = t;
            }
            emit(IR_IF_TRUE_GOTO, body_lbl, cv, op_none());
        }
        emit_goto(next_lbl);
        emit_label(body_lbl);
        if (body) {
            Operand v = Generate_IR(body);
            if (v.type != OP_NONE) emit_assign(res, v);
        }
        emit_goto(end);
        emit_label(next_lbl);
    }
    emit_label(end);
    return res;
}

/* ---------------------------------------------------------------------
 *  Main IR generation
 * ------------------------------------------------------------------- */
Operand Generate_IR(ASTNode *node) {
    if (!node) return op_none();

    switch (node->type) {

    /* 1) Program / Lists / Blocks */
    case NODE_PROGRAM:
    case NODE_DECL_LIST:
    case NODE_STMT_LIST:
    case NODE_BLOCK:
    case NODE_EXPR_STMT: {
        Operand last = op_none();
        for (size_t i = 0; i < node->child_count; i++)
            last = Generate_IR(node->children[i]);
        /* الـ expression statement يرجع قيمة آخر تعبير (للـ lambda/if كـ expression) */
        return node->type == NODE_EXPR_STMT ? last : op_none();
    }

    /* parameters are declarations only (no code) */
    case NODE_PARAM_LIST:
    case NODE_PARAM:
        return op_none();

    /* 2) Classes / Interfaces / Objects */
    case NODE_CLASS_DECL:
    case NODE_INTERFACE_DECL:
    case NODE_OBJECT_DECL: {
        /* a class is not code: only its methods (and nested classes) are emitted;
           property initializers belong to construction, not to the global code */
        Scope *saved_cs = cur_class_cs;
        cur_class_cs = class_scope_of(node->name);
        for (size_t i = 0; i < node->child_count; i++) {
            ASTNode *body = node->children[i];
            for (size_t j = 0; body && j < body->child_count; j++) {
                ASTNode *m = body->children[j];
                if (m->type == NODE_FUN_DECL || m->type == NODE_CLASS_DECL ||
                    m->type == NODE_INTERFACE_DECL || m->type == NODE_OBJECT_DECL)
                    Generate_IR(m);
            }
        }
        cur_class_cs = saved_cs;
        return op_none();
    }

    /* 3) Function declaration */
    case NODE_FUN_DECL: {
        IRList *prev_list = current_list;
        int prev_main = is_in_main_function;

        is_in_main_function = (node->name && strcmp(node->name, "main") == 0);
        current_list = is_in_main_function ? &main_list : &other_list;

        int saved_locals = nlocals, saved_method = method_ctx;
        method_ctx = (cur_class_cs != NULL && fun_depth_ir == 0);
        fun_depth_ir++;

        emit_label(op_label_named(node->name ? node->name : "fun"));

        /* the caller pushes arguments with PARAM; the callee receives them as ARG0, ARG1, ...
           (a method gets its receiver as ARG0, then the declared parameters) */
        int argi = 0;
        if (method_ctx) {
            emit_assign(op_ident("this"), op_ident("ARG0"));
            add_local("this");
            argi = 1;
        }
        for (size_t i = 0; i < node->child_count; i++) {
            ASTNode *pl = node->children[i];
            if (pl->type != NODE_PARAM_LIST) continue;
            for (size_t k = 0; k < pl->child_count; k++) {
                char argname[16];
                snprintf(argname, sizeof argname, "ARG%d", argi++);
                if (pl->children[k]->name) {
                    emit_assign(op_ident(pl->children[k]->name), op_ident(argname));
                    add_local(pl->children[k]->name);
                }
            }
        }
        for (size_t i = 0; i < node->child_count; i++)
            if (node->children[i]->type != NODE_PARAM_LIST) Generate_IR(node->children[i]);

        fun_depth_ir--;
        nlocals = saved_locals; method_ctx = saved_method;

        /* implicit return/halt only if the function does not already end with a jump */
        Instruction *last = current_list->tail;
        int ends_with_jump = last && (last->opcode == IR_RETURN || last->opcode == IR_HALT ||
                                      last->opcode == IR_THROW  || last->opcode == IR_GOTO);
        if (!ends_with_jump) {
            if (is_in_main_function) emit(IR_HALT, op_none(), op_none(), op_none());
            else                     emit(IR_RETURN, op_none(), op_none(), op_none());
        }

        current_list = prev_list;
        is_in_main_function = prev_main;
        return op_none();
    }

    /* 4) val / var */
    case NODE_VAR_DECL: {
        add_local(node->name);
        Operand var_op = op_ident(node->name ? node->name : "_var");
        if (node->child_count > 0) {
            Operand init = Generate_IR(node->children[0]);
            emit_assign(var_op, init);
        } else {
            emit_assign(var_op, op_null());
        }
        return var_op;
    }

    /* 5) Assignment (=, +=, -=, *=, /=, %=) */
    case NODE_ASSIGN_STMT: {
        if (node->child_count < 2) return op_none();
        ASTNode *lhs = node->children[0];
        OpCode cop = compound_opcode(node->name);
        Operand rhs = Generate_IR(node->children[1]);

        if (lhs->type == NODE_INDEX_EXPR && lhs->child_count >= 2) {
            Operand arr = Generate_IR(lhs->children[0]);
            Operand idx = Generate_IR(lhs->children[1]);
            if (cop != IR_NOP) {
                Operand cur = op_temp(), val = op_temp();
                emit(IR_INDEX_LOAD, cur, arr, idx);
                emit(cop, val, cur, rhs);
                rhs = val;
            }
            emit(IR_INDEX_STORE, arr, idx, rhs);
            return rhs;
        }
        if (lhs->type == NODE_MEMBER_EXPR && lhs->child_count >= 1) {
            Operand obj = Generate_IR(lhs->children[0]);
            const char *mname = lhs->name ? lhs->name : "";
            if (cop != IR_NOP) {
                Operand cur = op_temp(), val = op_temp();
                emit_member_load(cur, obj, mname);
                emit(cop, val, cur, rhs);
                rhs = val;
            }
            emit_member_store(obj, mname, rhs);
            return rhs;
        }

        int fidx = implicit_field(lhs);
        if (fidx >= 0) {                                   /* field = value  ->  this[idx] = value */
            if (cop != IR_NOP) {
                Operand cur = op_temp(), val = op_temp();
                emit(IR_INDEX_LOAD, cur, op_ident("this"), op_int(fidx));
                emit(cop, val, cur, rhs);
                rhs = val;
            }
            emit(IR_INDEX_STORE, op_ident("this"), op_int(fidx), rhs);
            return rhs;
        }

        Operand lhs_op = Generate_IR(lhs);
        if (cop != IR_NOP) {
            Operand tmp = op_temp();
            emit(cop, tmp, lhs_op, rhs);
            emit_assign(lhs_op, tmp);
        } else {
            emit_assign(lhs_op, rhs);
        }
        return lhs_op;
    }

    /* 6) Return */
    case NODE_RETURN_STMT: {
        if (node->child_count > 0) {
            Operand v = Generate_IR(node->children[0]);
            emit(IR_RETURN, op_none(), v, op_none());
        } else if (is_in_main_function) {
            emit(IR_HALT, op_none(), op_none(), op_none());
        } else {
            emit(IR_RETURN, op_none(), op_none(), op_none());
        }
        return op_none();
    }

    /* 7) If / when (statement أو expression) */
    case NODE_IF_STMT: {
        if (node->name && strcmp(node->name, "when") == 0) return gen_when(node);
        if (node->child_count == 0) return op_none();
        int has_else = node->child_count > 2;
        Operand res = has_else ? op_temp() : op_none();
        Operand label_else = op_label();
        Operand label_end  = has_else ? op_label() : op_none();

        Operand cond = Generate_IR(node->children[0]);
        emit(IR_IF_FALSE_GOTO, label_else, cond, op_none());

        if (node->child_count > 1) {
            Operand v = Generate_IR(node->children[1]);
            if (has_else && v.type != OP_NONE) emit_assign(res, v);
        }
        if (has_else) {
            emit_goto(label_end);
            emit_label(label_else);
            Operand v = Generate_IR(node->children[2]);
            if (v.type != OP_NONE) emit_assign(res, v);
            emit_label(label_end);
        } else {
            emit_label(label_else);
        }
        return res;
    }

    /* 8) While */
    case NODE_WHILE_STMT: {
        if (node->child_count < 2) return op_none();
        Operand lbl_cond = op_label();
        Operand lbl_end  = op_label();
        push_loop(lbl_end, lbl_cond);

        emit_label(lbl_cond);
        Operand cond = Generate_IR(node->children[0]);
        emit(IR_IF_FALSE_GOTO, lbl_end, cond, op_none());
        Generate_IR(node->children[1]);
        emit_goto(lbl_cond);
        emit_label(lbl_end);

        pop_loop();
        return op_none();
    }

    /* 8b) Do-while */
    case NODE_DO_WHILE_STMT:
        gen_do_while(node);
        return op_none();

    /* 9) For */
    case NODE_FOR_STMT:
        gen_for(node);
        return op_none();

    /* 9b) break / continue */
    case NODE_BREAK_STMT:
        if (loop_depth > 0) emit_goto(break_stack[loop_depth - 1]);
        else fprintf(stderr, "IR warning: 'break' outside of a loop.\n");
        return op_none();

    case NODE_CONTINUE_STMT:
        if (loop_depth > 0) emit_goto(continue_stack[loop_depth - 1]);
        else fprintf(stderr, "IR warning: 'continue' outside of a loop.\n");
        return op_none();

    /* 9c) throw */
    case NODE_THROW_STMT: {
        /* no exceptions in the 3AC interpreter: an uncaught throw prints and stops */
        Operand v = node->child_count > 0 ? Generate_IR(node->children[0]) : op_none();
        emit(IR_PRINT, op_none(), v, op_none());
        emit(IR_HALT, op_none(), op_none(), op_none());
        return op_none();
    }

    /* 10) Try / Catch (توليد الـ children بالترتيب؛ exception tables خارج نطاق الـ IR الحالي) */
    case NODE_TRY_STMT:
        /* nothing can throw at run time, so the catch clauses never run:
           emit the try block and the finally block only */
        for (size_t i = 0; i < node->child_count; i++) {
            ASTNode *c = node->children[i];
            if (c->type == NODE_STMT_LIST) continue;           /* catch clauses */
            Generate_IR(c);
        }
        return op_none();
    case NODE_CATCH_CLAUSE:
        return op_none();

    /* 11) Binary expressions */
    case NODE_BINARY_EXPR: {
        if (node->child_count < 2) return op_none();
        const char *op = node->name ? node->name : "";

        if (strcmp(op, "&&") == 0) return gen_short_circuit(node, 1);
        if (strcmp(op, "||") == 0) return gen_short_circuit(node, 0);
        if (strcmp(op, "?:") == 0) return gen_elvis(node);

        OpCode opc = binary_opcode(op);

        if (opc == IR_IN || opc == IR_NOT_IN) {
            ASTNode *r = node->children[1];
            if (r->type == NODE_BINARY_EXPR && r->name && !strcmp(r->name, "..") && r->child_count >= 2) {
                /* x in a..b   ==   x >= a && x <= b */
                Operand x  = Generate_IR(node->children[0]);
                Operand lo = Generate_IR(r->children[0]);
                Operand hi = Generate_IR(r->children[1]);
                Operand res = op_temp(), end = op_label(), t2 = op_temp();
                emit(IR_GE, res, x, lo);
                emit(IR_IF_FALSE_GOTO, end, res, op_none());
                emit(IR_LE, t2, x, hi);
                emit_assign(res, t2);
                emit_label(end);
                if (opc == IR_NOT_IN) { Operand n = op_temp(); emit(IR_EQ, n, res, op_bool(0)); return n; }
                return res;
            }
            fprintf(stderr, "IR warning: 'in' is supported only with a range (a..b).\n");
        }
        if (opc == IR_AS || opc == IR_AS_SAFE) {              /* no run-time types: a no-op */
            return Generate_IR(node->children[0]);
        }
        if (opc == IR_IS || opc == IR_NOT_IS)
            fprintf(stderr, "IR warning: 'is' needs run-time type information (not in the 3AC interpreter).\n");
        if (opc == IR_RANGE)
            fprintf(stderr, "IR warning: a range value outside 'for' / 'in' is not supported.\n");

        Operand a1 = Generate_IR(node->children[0]);
        Operand a2;
        if (is_type_op(opc) && node->children[1] && node->children[1]->name)
            a2 = op_type(node->children[1]->name);   /* الـ type مش قيمة */
        else
            a2 = Generate_IR(node->children[1]);

        if (opc == IR_NOP) fprintf(stderr, "IR warning: unknown binary operator '%s'.\n", op);
        Operand res = op_temp();
        emit(opc, res, a1, a2);
        return res;
    }

    /* 12) Unary expressions */
    case NODE_UNARY_EXPR: {
        if (node->child_count < 1) return op_none();
        const char *op = node->name ? node->name : "";
        Operand target = Generate_IR(node->children[0]);

        if (!strcmp(op, "++(pre)") || !strcmp(op, "--(pre)")) {
            Operand tmp = op_temp();
            emit(op[0] == '+' ? IR_ADD : IR_SUB, tmp, target, op_int(1));
            assign_back(node->children[0], target, tmp);
            return target;
        }
        if (!strcmp(op, "++(post)") || !strcmp(op, "--(post)")) {
            Operand old = op_temp();
            emit_assign(old, target);
            Operand tmp = op_temp();
            emit(op[0] == '+' ? IR_ADD : IR_SUB, tmp, target, op_int(1));
            assign_back(node->children[0], target, tmp);
            return old;
        }

        /* the 3AC language has no unary instructions: lower them */
        if (!strcmp(op, "-"))  { Operand r = op_temp(); emit(IR_SUB, r, op_int(0), target); return r; }
        if (!strcmp(op, "+") || !strcmp(op, "!!")) { Operand r = op_temp(); emit_assign(r, target); return r; }
        if (!strcmp(op, "!"))  { Operand r = op_temp(); emit(IR_EQ, r, target, op_bool(0)); return r; }

        OpCode opc = !strcmp(op, "-")  ? IR_UNARY_MINUS :
                     !strcmp(op, "+")  ? IR_UNARY_PLUS  :
                     !strcmp(op, "!")  ? IR_NOT         :
                     !strcmp(op, "!!") ? IR_NOT_NULL    : IR_NOP;
        if (opc == IR_NOP) fprintf(stderr, "IR warning: unknown unary operator '%s'.\n", op);
        Operand res = op_temp();
        emit(opc, res, target, op_none());
        return res;
    }

    /* 13) Function call */
    case NODE_CALL_EXPR: {
        if (node->child_count == 0) return op_none();
        ASTNode *callee = node->children[0];
        ASTNode *argn = (node->child_count > 1 && node->children[1]->type == NODE_ARG_LIST) ? node->children[1] : NULL;
        size_t nargs = argn ? argn->child_count : 0;

        if (callee->type == NODE_IDENT_EXPR && callee->name) {
            const char *fn = callee->name;

            /* println(x) / print(x)  ->  PRINT */
            if (!strcmp(fn, "println") || !strcmp(fn, "print")) {
                if (nargs == 0) emit(IR_PRINT, op_none(), op_string(""), op_none());
                for (size_t i = 0; i < nargs; i++) {
                    Operand v = Generate_IR(argn->children[i]);
                    emit(IR_PRINT, op_none(), v, op_none());
                }
                return op_none();
            }
            /* arrayOf(a, b, c) / intArrayOf / listOf ...  ->  heap block */
            if (!strcmp(fn, "arrayOf") || !strcmp(fn, "intArrayOf") || !strcmp(fn, "listOf") ||
                !strcmp(fn, "mutableListOf")) {
                Operand arr = op_temp();
                emit(IR_ALLOC_OBJ, arr, op_int((long long)nargs), op_none());
                for (size_t i = 0; i < nargs; i++) {
                    Operand v = Generate_IR(argn->children[i]);
                    emit(IR_INDEX_STORE, arr, op_int((long long)i), v);
                }
                return arr;
            }
            /* IntArray(n)  ->  ALLOC_HEAP n cells */
            if (!strcmp(fn, "IntArray") && nargs == 1) {
                Operand n = Generate_IR(argn->children[0]);
                Operand arr = op_temp();
                emit(IR_ALLOC_OBJ, arr, n, op_none());
                return arr;
            }
            /* Person(a, b)  ->  object on the heap, ctor args stored in the fields in order */
            Scope *cs = user_class_scope(fn);
            if (cs) {
                Operand obj = op_temp();
                emit(IR_ALLOC_OBJ, obj, op_int(class_field_count(cs)), op_none());
                for (size_t i = 0; i < nargs; i++) {
                    Operand v = Generate_IR(argn->children[i]);
                    emit(IR_INDEX_STORE, obj, op_int((long long)i), v);
                }
                return obj;
            }
        }

        /* helper()  inside a method of the same class  ->  CALL with `this` as ARG0 */
        if (callee->type == NODE_IDENT_EXPR && callee->name && method_ctx && is_method_of(cur_class_cs, callee->name)) {
            Operand *mv = (Operand *)malloc((nargs ? nargs : 1) * sizeof(Operand));
            if (!mv) { fprintf(stderr, "Out of memory.\n"); exit(1); }
            for (size_t i = 0; i < nargs; i++) mv[i] = Generate_IR(argn->children[i]);
            emit(IR_PARAM, op_none(), op_ident("this"), op_none());
            for (size_t i = 0; i < nargs; i++) emit(IR_PARAM, op_none(), mv[i], op_none());
            free(mv);
            Operand res = op_temp();
            emit(IR_CALL, res, op_ident(callee->name), op_int((long long)nargs + 1));
            return res;
        }

        /* obj.method(args)  ->  CALL method with obj as the first PARAM */
        if (callee->type == NODE_MEMBER_EXPR && callee->child_count > 0 && callee->name) {
            Operand recv = Generate_IR(callee->children[0]);
            Operand *mv = (Operand *)malloc((nargs ? nargs : 1) * sizeof(Operand));
            if (!mv) { fprintf(stderr, "Out of memory.\n"); exit(1); }
            for (size_t i = 0; i < nargs; i++) mv[i] = Generate_IR(argn->children[i]);
            emit(IR_PARAM, op_none(), recv, op_none());
            for (size_t i = 0; i < nargs; i++) emit(IR_PARAM, op_none(), mv[i], op_none());
            free(mv);
            Operand res = op_temp();
            emit(IR_CALL, res, op_ident(callee->name), op_int((long long)nargs + 1));
            return res;
        }

        Operand func = Generate_IR(callee);
        int num_args = 0;

        if (node->child_count > 1 && node->children[1]->type == NODE_ARG_LIST) {
            ASTNode *args = node->children[1];
            /* نقيّم كل الـ args أولا ثم نصدر PARAM (يمنع تداخل PARAM مع calls متداخلة) */
            Operand *vals = (Operand *)malloc((args->child_count ? args->child_count : 1) * sizeof(Operand));
            if (!vals) { fprintf(stderr, "Out of memory.\n"); exit(1); }
            for (size_t i = 0; i < args->child_count; i++)
                vals[i] = Generate_IR(args->children[i]);
            for (size_t i = 0; i < args->child_count; i++) {
                emit(IR_PARAM, op_none(), vals[i], op_none());
                num_args++;
            }
            free(vals);
        }

        Operand res = op_temp();
        emit(IR_CALL, res, func, op_int(num_args));
        return res;
    }

    /* 14) Member / Index access */
    case NODE_MEMBER_EXPR: {
        if (node->child_count == 0) return op_none();
        Operand obj = Generate_IR(node->children[0]);
        Operand res = op_temp();
        if (node->type_name && strcmp(node->type_name, "?.") == 0) {
            /* a?.b  ==  if (a == null) null else a.b */
            Operand end = op_label(), is_null = op_temp(), val = op_temp();
            emit_assign(res, op_null());
            emit(IR_EQ, is_null, obj, op_null());
            emit(IR_IF_TRUE_GOTO, end, is_null, op_none());
            emit_member_load(val, obj, node->name ? node->name : "");
            emit_assign(res, val);
            emit_label(end);
            return res;
        }
        emit_member_load(res, obj, node->name ? node->name : "");
        return res;
    }
    case NODE_INDEX_EXPR: {
        if (node->child_count < 2) return op_none();
        Operand arr = Generate_IR(node->children[0]);
        Operand idx = Generate_IR(node->children[1]);
        Operand res = op_temp();
        emit(IR_INDEX_LOAD, res, arr, idx);
        return res;
    }

    /* 15) Identifiers & literals */
    case NODE_IDENT_EXPR: {
        int idx = implicit_field(node);
        if (idx >= 0) {
            Operand r = op_temp();
            emit(IR_INDEX_LOAD, r, op_ident("this"), op_int(idx));
            return r;
        }
        return op_ident(node->name);
    }
    case NODE_INT_LITERAL:    return op_int(node->int_val);
    case NODE_FLOAT_LITERAL:  return op_float(node->float_val);
    case NODE_STRING_LITERAL: return op_string(node->str_val);
    case NODE_BOOL_LITERAL:   return op_bool((int)node->int_val);
    case NODE_NULL_LITERAL:   return op_null();

    default: {
        Operand last = op_none();
        for (size_t i = 0; i < node->child_count; i++)
            last = Generate_IR(node->children[i]);
        return last;
    }
    }
}