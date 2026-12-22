#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>
#include "semantics.h"

/* private flag bits kept on Symbol->flags (never printed by the table) */
#define SEM_HAS_INIT (1 << 28)   /* val/var declared WITH an initializer     */
#define SEM_DEFAULTS (1 << 29)   /* function has parameters with defaults    */

/* ----------------------------------------------------------------------
 *  State
 * -------------------------------------------------------------------- */
typedef struct Env { Symbol *head; struct Env *parent; } Env;

static Env        *env = NULL;           /* local scopes (blocks, params)     */
static Scope      *gscope = NULL;        /* file scope of the symbol table    */
static const char *cur_class = NULL;     /* class whose body we are visiting  */
static Type       *cur_ret = NULL;       /* declared return type of the fun   */
static int         cur_ret_known = 0;
static int         fun_depth = 0;
static int         loop_depth = 0;

#define MAX_NN 128                       /* smart-cast facts: "x != null"     */
static const char *nn_names[MAX_NN];
static int         nn_n = 0;

static Type *visit(ASTNode *n);

/* ----------------------------------------------------------------------
 *  Diagnostics
 * -------------------------------------------------------------------- */
static void sem_error(int line, const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    fprintf(stderr, "Semantic Error (line %d): ", line);
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    va_end(ap);
    semantic_errors++;
}

static void sem_warn(int line, const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    fprintf(stderr, "Semantic Warning (line %d): ", line);
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    va_end(ap);
    semantic_warnings++;
}

static const char *ts(Type *t, char *buf) {      /* buf must hold >= 160 bytes */
    buf[0] = '\0';
    type_to_string(t, buf, 160);
    return buf;
}

/* ----------------------------------------------------------------------
 *  Basic type helpers
 * -------------------------------------------------------------------- */
static Type *T(const char *name) { return create_base_type(name, NULL); }

static int is_base_named(const Type *t, const char *name) {
    return t && t->kind == TYPE_BASE && t->name && strcmp(t->name, name) == 0;
}
static int is_nullable(const Type *t) { return t && t->kind == TYPE_NULLABLE; }
static Type *non_null(Type *t) { return is_nullable(t) ? t->inner : t; }
static int is_nothing(const Type *t) { return is_base_named(t, "Nothing"); }

static int numeric_rank(const Type *t) {
    if (is_base_named(t, "Byte"))   return 1;
    if (is_base_named(t, "Short"))  return 2;
    if (is_base_named(t, "Int"))    return 3;
    if (is_base_named(t, "Long"))   return 4;
    if (is_base_named(t, "Float"))  return 5;
    if (is_base_named(t, "Double")) return 6;
    return 0;
}

int is_numeric_type(const Type *t) {
    if (!t) return 0;
    if (t->kind == TYPE_NULLABLE) return is_numeric_type(t->inner);
    return numeric_rank(t) > 0;
}

int is_boolean_type(const Type *t) {
    if (!t) return 0;
    if (t->kind == TYPE_NULLABLE) return is_boolean_type(t->inner);
    return is_base_named(t, "Boolean");
}

static int is_integral(const Type *t) { int r = numeric_rank(t); return r >= 1 && r <= 4; }

/* final built-in value types: nothing else can be a subtype of them */
static int is_prim(const Type *t) {
    return t && t->kind == TYPE_BASE &&
           (numeric_rank(t) > 0 || is_base_named(t, "Boolean") ||
            is_base_named(t, "Char") || is_base_named(t, "String") ||
            is_base_named(t, "Unit"));
}

static int class_kind(SymbolKind k) {
    return k == SYM_CLASS || k == SYM_INTERFACE || k == SYM_OBJECT;
}

static Symbol *class_symbol(const char *name) {
    Symbol *s = name ? lookup_symbol(name) : NULL;
    return (s && class_kind(s->kind)) ? s : NULL;
}

static int is_user_class(const char *name) {
    Symbol *s = class_symbol(name);
    return s && s->scope && s->scope->kind != SCOPE_BUILTIN;
}

/* ----------------------------------------------------------------------
 *  Parsing the type strings stored in the AST ("Int", "String?", "List<Int>")
 * -------------------------------------------------------------------- */
static Type *parse_type_n(const char *s, size_t len) {
    while (len && isspace((unsigned char)s[0])) { s++; len--; }
    while (len && isspace((unsigned char)s[len - 1])) len--;
    if (!len) return NULL;
    if (s[len - 1] == '?') {
        Type *in = parse_type_n(s, len - 1);
        return in ? create_nullable_type(in) : NULL;
    }
    if (s[0] == '(') return NULL;                 /* function types: unknown */

    size_t lt = 0; int has = 0;
    for (size_t i = 0; i < len; i++) if (s[i] == '<') { lt = i; has = 1; break; }

    char name[128];
    size_t nl = has ? lt : len;
    if (nl >= sizeof name) nl = sizeof name - 1;
    memcpy(name, s, nl); name[nl] = '\0';

    TypeList *args = NULL;
    if (has && s[len - 1] == '>') {
        int depth = 0; size_t start = lt + 1;
        for (size_t i = lt + 1; i + 1 < len; i++) {
            if (s[i] == '<') depth++;
            else if (s[i] == '>') depth--;
            else if (s[i] == ',' && depth == 0) {
                args = typelist_append(args, parse_type_n(s + start, i - start));
                start = i + 1;
            }
        }
        args = typelist_append(args, parse_type_n(s + start, len - 1 - start));
    }
    return create_base_type(name, args);
}

static Type *parse_type(const char *s) { return s ? parse_type_n(s, strlen(s)) : NULL; }

/* the AST stores a type operand of is / as either in type_name or in name */
static const char *type_operand_name(ASTNode *n) {
    if (!n) return NULL;
    return n->type_name ? n->type_name : n->name;
}

/* ----------------------------------------------------------------------
 *  Subtyping (spec ch.2.3, simplified: no variance, no user hierarchies)
 *  NULL (= unknown type) is compatible with everything so that one error
 *  does not produce a cascade of follow-up errors.
 * -------------------------------------------------------------------- */
static const char *builtin_super(const char *n) {
    static const char *tbl[][2] = {
        {"MutableList", "List"}, {"MutableSet", "Set"}, {"MutableMap", "Map"},
        {"RuntimeException", "Exception"}, {"IllegalArgumentException", "RuntimeException"},
        {"IllegalStateException", "RuntimeException"}, {"Exception", "Throwable"}
    };
    for (unsigned i = 0; i < sizeof tbl / sizeof tbl[0]; i++)
        if (strcmp(tbl[i][0], n) == 0) return tbl[i][1];
    return NULL;
}

static int subtype(Type *a, Type *b) {
    if (!a || !b) return 1;
    if (b->kind == TYPE_FUNCTION || a->kind == TYPE_FUNCTION)
        return b->kind == a->kind || is_base_named(b, "Any") || is_nullable(b);

    if (is_nullable(a) && is_nothing(a->inner)) return is_nullable(b) || is_base_named(b, "Any?");
    if (is_nullable(b)) return subtype(is_nullable(a) ? a->inner : a, b->inner);
    if (is_nullable(a)) return 0;                 /* T? is never a subtype of T */

    if (is_nothing(a)) return 1;
    if (strcmp(a->name, b->name) == 0) return 1;
    if (strcmp(b->name, "Any") == 0) return 1;
    if (strcmp(b->name, "Number") == 0) return numeric_rank(a) > 0 || !class_symbol(a->name);
    if (strcmp(b->name, "Comparable") == 0) return 1;

    /* unknown name = most likely a type parameter -> be lenient */
    if (!class_symbol(a->name) || !class_symbol(b->name)) return 1;

    for (const char *c = builtin_super(a->name); c; c = builtin_super(c))
        if (strcmp(c, b->name) == 0) return 1;

    if (is_prim(a) || is_prim(b)) return 0;
    if (is_user_class(a->name) || is_user_class(b->name)) return 1;  /* hierarchy unknown */
    return 0;
}

int are_types_compatible(Type *expected, Type *actual) { return subtype(actual, expected); }

static int is_int_lit(ASTNode *e, long long *v) {
    if (!e) return 0;
    if (e->type == NODE_INT_LITERAL && !e->type_name) { *v = e->int_val; return 1; }
    if (e->type == NODE_UNARY_EXPR && e->name && strcmp(e->name, "-") == 0 &&
        e->child_count > 0 && e->children[0]->type == NODE_INT_LITERAL && !e->children[0]->type_name) {
        *v = -e->children[0]->int_val; return 1;
    }
    return 0;
}

/* integer literals (ILT, spec 2.1.10) may initialize Byte / Short / Long */
static int assignable(Type *expected, ASTNode *e, Type *actual) {
    if (subtype(actual, expected)) return 1;
    long long v;
    if (is_int_lit(e, &v)) {
        Type *x = non_null(expected);
        if (is_base_named(x, "Long")) return 1;
        if (is_base_named(x, "Short")) return v >= -32768 && v <= 32767;
        if (is_base_named(x, "Byte"))  return v >= -128 && v <= 127;
    }
    return 0;
}

static Type *lub(Type *a, Type *b) {
    if (!a || !b) return NULL;
    if (subtype(a, b)) return b;
    if (subtype(b, a)) return a;
    return (is_nullable(a) || is_nullable(b)) ? create_nullable_type(T("Any")) : T("Any");
}

/* ----------------------------------------------------------------------
 *  Local environments
 * -------------------------------------------------------------------- */
static void push_env(void) {
    Env *e = (Env *)calloc(1, sizeof(Env));
    if (!e) { fprintf(stderr, "Fatal: out of memory\n"); exit(1); }
    e->parent = env; env = e;
}

static void pop_env(void) {
    if (!env) return;
    Env *e = env; env = e->parent; free(e);      /* symbols are kept (cheap) */
}

static void kill_nonnull(const char *name) {
    for (int i = 0; i < nn_n; i++)
        if (nn_names[i] && strcmp(nn_names[i], name) == 0) nn_names[i] = "";
}
static void mark_nonnull(const char *name) { if (name && nn_n < MAX_NN) nn_names[nn_n++] = name; }
static int  is_nonnull(const char *name) {
    for (int i = 0; i < nn_n; i++) if (strcmp(nn_names[i], name) == 0) return 1;
    return 0;
}

static Symbol *declare_local(const char *name, Type *type, SymbolKind kind, int flags, int line) {
    Symbol *s = create_symbol(name, type, kind, flags);
    s->line = line;
    s->next = env ? env->head : NULL;
    if (env) env->head = s;
    kill_nonnull(name);
    return s;
}

static Symbol *lookup_local(const char *name) {
    for (Env *e = env; e; e = e->parent)
        for (Symbol *s = e->head; s; s = s->next)
            if (s->kind != SYM_FUNCTION && strcmp(s->name, name) == 0) return s;
    return NULL;
}

static Symbol *scope_find(Scope *sc, const char *name, int want_fun) {
    if (!sc) return NULL;
    for (Symbol *s = sc->head; s; s = s->next)
        if (strcmp(s->name, name) == 0 && ((s->kind == SYM_FUNCTION) == want_fun)) return s;
    return NULL;
}

/* body scope of class / object / interface `name` (child of the file scope) */
static Scope *find_class_scope(const char *name) {
    Symbol *c = class_symbol(name);
    if (!c || !c->scope) return NULL;
    /* a class has a ctor scope whose child is the class-body scope;
       objects / interfaces have the class-body scope directly */
    for (Scope *s = c->scope->first_child; s; s = s->next_sibling) {
        if (s->kind == SCOPE_CLASS && strcmp(s->name, name) == 0) return s;
        if (s->kind == SCOPE_CTOR && strcmp(s->name, name) == 0)
            for (Scope *t = s->first_child; t; t = t->next_sibling)
                if (t->kind == SCOPE_CLASS && strcmp(t->name, name) == 0) return t;
    }
    return NULL;
}

/* local -> members of the current class -> file scope -> builtin */
static Symbol *find_symbol(const char *name) {
    Symbol *s = lookup_local(name);
    if (s) return s;
    if (cur_class) {
        s = scope_find(find_class_scope(cur_class), name, 0);
        if (s) return s;
    }
    return lookup_symbol(name);
}

/* ----------------------------------------------------------------------
 *  Smart casts (spec 14.1, very small subset: x != null / x == null)
 * -------------------------------------------------------------------- */
static void extract_facts(ASTNode *c, int positive) {
    if (!c) return;
    if (c->type == NODE_UNARY_EXPR && c->name && strcmp(c->name, "!") == 0 && c->child_count) {
        extract_facts(c->children[0], !positive); return;
    }
    if (c->type != NODE_BINARY_EXPR || !c->name || c->child_count < 2) return;
    const char *op = c->name;
    ASTNode *a = c->children[0], *b = c->children[1];

    if (strcmp(op, "&&") == 0) { if (positive)  { extract_facts(a, 1); extract_facts(b, 1); } return; }
    if (strcmp(op, "||") == 0) { if (!positive) { extract_facts(a, 0); extract_facts(b, 0); } return; }

    int eq = !strcmp(op, "==") || !strcmp(op, "===");
    int ne = !strcmp(op, "!=") || !strcmp(op, "!==");
    if (!eq && !ne) return;

    ASTNode *id = NULL;
    if (b->type == NODE_NULL_LITERAL && a->type == NODE_IDENT_EXPR) id = a;
    else if (a->type == NODE_NULL_LITERAL && b->type == NODE_IDENT_EXPR) id = b;
    if (id && id->name && ((ne && positive) || (eq && !positive))) mark_nonnull(id->name);
}

/* does control never fall out of this statement? (return / throw / ...) */
static int always_jumps(ASTNode *n, int include_loop_jumps) {
    if (!n) return 0;
    switch (n->type) {
    case NODE_RETURN_STMT: case NODE_THROW_STMT: return 1;
    case NODE_BREAK_STMT: case NODE_CONTINUE_STMT: return include_loop_jumps;
    case NODE_BLOCK: case NODE_STMT_LIST: case NODE_EXPR_STMT:
        for (size_t i = 0; i < n->child_count; i++)
            if (always_jumps(n->children[i], include_loop_jumps)) return 1;
        return 0;
    case NODE_IF_STMT:
        if (n->name && !strcmp(n->name, "when")) return 0;
        return n->child_count > 2 && always_jumps(n->children[1], include_loop_jumps)
                                  && always_jumps(n->children[2], include_loop_jumps);
    case NODE_WHILE_STMT:
        return n->child_count > 0 && n->children[0]->type == NODE_BOOL_LITERAL && n->children[0]->int_val;
    case NODE_TRY_STMT: {
        /* children: try block, [STMT_LIST of catch clauses], [finally block] */
        if (n->child_count && n->children[n->child_count - 1]->name &&
            !strcmp(n->children[n->child_count - 1]->name, "finally") &&
            always_jumps(n->children[n->child_count - 1], include_loop_jumps)) return 1;
        if (!n->child_count || !always_jumps(n->children[0], include_loop_jumps)) return 0;
        for (size_t i = 1; i < n->child_count; i++)
            if (n->children[i]->type == NODE_STMT_LIST)
                for (size_t j = 0; j < n->children[i]->child_count; j++)
                    if (!always_jumps(n->children[i]->children[j], include_loop_jumps)) return 0;
        return 1;
    }
    case NODE_CATCH_CLAUSE:
        for (size_t i = 0; i < n->child_count; i++)
            if (always_jumps(n->children[i], include_loop_jumps)) return 1;
        return 0;
    default: return 0;
    }
}

/* ----------------------------------------------------------------------
 *  Operators
 * -------------------------------------------------------------------- */
static void require_bool(Type *t, int line, const char *what) {
    if (!t || is_nothing(t)) return;
    if (is_nullable(t) || (is_prim(t) && !is_base_named(t, "Boolean"))) {
        char b[160];
        sem_error(line, "condition of '%s' must be Boolean, but found '%s'.", what, ts(t, b));
    }
}

static Type *range_type(Type *l, Type *r, int line) {
    Type *a = non_null(l), *b = non_null(r);
    if (!a || !b) return NULL;
    if (is_base_named(a, "Char") && is_base_named(b, "Char")) return T("CharRange");
    if (is_integral(a) && is_integral(b))
        return (numeric_rank(a) == 4 || numeric_rank(b) == 4) ? T("LongRange") : T("IntRange");
    if (numeric_rank(a) && numeric_rank(b)) return T("ClosedRange");
    if (is_prim(a) && is_prim(b)) {
        char x[160], y[160];
        sem_error(line, "operator '..' cannot be applied to '%s' and '%s'.", ts(l, x), ts(r, y));
    }
    return NULL;
}

/* result type of  l <op> r  for + - * / %  (NULL = unknown / user operator) */
static Type *arith_result(const char *op, Type *l, Type *r, int line) {
    if (!l || !r) {
        Type *o = l ? l : r;
        if (o && !strcmp(op, "+") && is_base_named(non_null(o), "String")) return T("String");
        return NULL;
    }
    char x[160], y[160];
    if (!strcmp(op, "+") && is_base_named(non_null(l), "String")) return T("String");

    Type *a = non_null(l), *b = non_null(r);
    int ra = numeric_rank(a), rb = numeric_rank(b);

    if (ra && rb) {
        if (is_nullable(l) || is_nullable(r)) {
            sem_error(line, "operator '%s' cannot be applied to nullable operand ('%s', '%s'); use ?. , ?: or !!.",
                      op, ts(l, x), ts(r, y));
            return NULL;
        }
        int m = ra > rb ? ra : rb;
        if (m < 3) m = 3;                               /* Byte/Short promote to Int */
        static const char *names[] = {"", "", "", "Int", "Long", "Float", "Double"};
        return T(names[m]);
    }
    if (is_base_named(a, "Char") && !is_nullable(l)) {
        if (rb == 3 && (!strcmp(op, "+") || !strcmp(op, "-"))) return T("Char");
        if (is_base_named(b, "Char") && !strcmp(op, "-")) return T("Int");
    }
    /* user classes / collections may overload the operator: do not guess */
    if (!is_prim(a) || !is_prim(b)) return NULL;
    sem_error(line, "operator '%s' cannot be applied to '%s' and '%s'.", op, ts(l, x), ts(r, y));
    return NULL;
}

static Type *check_binary(ASTNode *n) {
    const char *op = n->name ? n->name : "";
    if (n->child_count < 2) return NULL;
    ASTNode *ca = n->children[0], *cb = n->children[1];
    char x[160], y[160];

    if (!strcmp(op, "&&") || !strcmp(op, "||")) {
        Type *l = visit(ca);
        int save = nn_n;
        extract_facts(ca, !strcmp(op, "&&") ? 1 : 0);
        Type *r = visit(cb);
        nn_n = save;
        require_bool(l, n->line, op);
        require_bool(r, n->line, op);
        return T("Boolean");
    }
    if (!strcmp(op, "is") || !strcmp(op, "!is")) {
        visit(ca);
        return T("Boolean");
    }
    if (!strcmp(op, "as") || !strcmp(op, "as?")) {
        visit(ca);
        Type *t = parse_type(type_operand_name(cb));
        if (t && !strcmp(op, "as?")) return create_nullable_type(t);
        return t;
    }

    Type *l = visit(ca);
    Type *r = visit(cb);

    if (!strcmp(op, "?:")) {
        if (l && !is_nullable(l) && !is_nothing(l))
            sem_warn(n->line, "elvis operator (?:) is useless: left side has non-null type '%s'.", ts(l, x));
        if (!l || !r) return NULL;
        Type *nl = non_null(l);
        if (is_nothing(r)) return nl;
        return lub(nl, r);
    }
    if (!strcmp(op, "in") || !strcmp(op, "!in")) return T("Boolean");
    if (!strcmp(op, "..") || !strcmp(op, "..<")) return range_type(l, r, n->line);

    if (!strcmp(op, "+") || !strcmp(op, "-") || !strcmp(op, "*") ||
        !strcmp(op, "/") || !strcmp(op, "%"))
        return arith_result(op, l, r, n->line);

    if (!strcmp(op, "<") || !strcmp(op, ">") || !strcmp(op, "<=") || !strcmp(op, ">=")) {
        if (l && r) {
            Type *a = non_null(l), *b = non_null(r);
            int both_num = numeric_rank(a) && numeric_rank(b);
            int same_cmp = is_prim(a) && is_prim(b) && !strcmp(a->name, b->name) &&
                           (is_base_named(a, "String") || is_base_named(a, "Char"));
            if ((both_num || same_cmp) && (is_nullable(l) || is_nullable(r)))
                sem_error(n->line, "operator '%s' cannot be applied to nullable operand ('%s', '%s').", op, ts(l, x), ts(r, y));
            else if (!both_num && !same_cmp && is_prim(a) && is_prim(b))
                sem_error(n->line, "operator '%s' cannot be applied to '%s' and '%s'.", op, ts(l, x), ts(r, y));
        }
        return T("Boolean");
    }

    if (!strcmp(op, "==") || !strcmp(op, "!=") || !strcmp(op, "===") || !strcmp(op, "!==")) {
        if (l && r) {
            Type *a = non_null(l), *b = non_null(r);
            long long v;
            int lit_ok = (is_int_lit(ca, &v) && is_integral(b)) || (is_int_lit(cb, &v) && is_integral(a));
            if (!lit_ok && is_prim(a) && is_prim(b) && strcmp(a->name, b->name) != 0)
                sem_error(n->line, "operator '%s' cannot be applied to '%s' and '%s' (types are unrelated).", op, ts(l, x), ts(r, y));
        }
        return T("Boolean");
    }
    return NULL;
}

/* ----------------------------------------------------------------------
 *  Calls and overload resolution (spec ch.11, simplified)
 * -------------------------------------------------------------------- */
#define MAX_CAND 32

static int collect_in_scope(Scope *sc, const char *name, Symbol **out, int n) {
    if (!sc) return n;
    for (Symbol *s = sc->head; s && n < MAX_CAND; s = s->next)
        if (s->kind == SYM_FUNCTION && strcmp(s->name, name) == 0) out[n++] = s;
    return n;
}

/* the innermost level that has a function of that name wins (shadowing) */
static int collect_funs(const char *name, Symbol **out) {
    int n = 0;
    for (Env *e = env; e && !n; e = e->parent)
        for (Symbol *s = e->head; s && n < MAX_CAND; s = s->next)
            if (s->kind == SYM_FUNCTION && strcmp(s->name, name) == 0) out[n++] = s;
    if (!n && cur_class) n = collect_in_scope(find_class_scope(cur_class), name, out, n);
    for (Scope *sc = gscope; sc && !n; sc = sc->parent) n = collect_in_scope(sc, name, out, n);
    return n;
}

static int param_count(Symbol *f, int *vararg) {
    int np = 0; *vararg = 0;
    for (Symbol *p = f->params; p; p = p->next) { np++; if (p->flags & MODF_VARARG) *vararg = 1; }
    return np;
}

static int arity_ok(Symbol *f, int na) {
    int va; int np = param_count(f, &va);
    if (va) return na >= np - 1;
    if (na > np) return 0;
    if (na < np && !(f->flags & SEM_DEFAULTS)) return 0;
    return 1;
}

static int args_ok(Symbol *f, Type **at, ASTNode **an, int na, int *bad) {
    Symbol *p = f->params;
    for (int i = 0; i < na; i++) {
        if (!p) return 1;
        if (!assignable(p->type, an[i], at[i])) { *bad = i; return 0; }
        if (!(p->flags & MODF_VARARG)) p = p->next;
    }
    return 1;
}

static int int_pref(Type *t) {
    t = non_null(t);
    if (is_base_named(t, "Int")) return 4;
    if (is_base_named(t, "Short")) return 3;
    if (is_base_named(t, "Byte")) return 2;
    if (is_base_named(t, "Long")) return 1;
    return 0;
}

/* a is at least as specific as b if every parameter type of a fits b's */
static int more_specific(Symbol *a, Symbol *b) {
    Symbol *pa = a->params, *pb = b->params;
    for (; pa && pb; pa = pa->next, pb = pb->next) {
        if (subtype(pa->type, pb->type)) continue;
        if (int_pref(pa->type) && int_pref(pb->type) && int_pref(pa->type) >= int_pref(pb->type)) continue;
        return 0;
    }
    return 1;
}

static Type *resolve_call(const char *name, Symbol **c, int nc, Type **at, ASTNode **an, int na, int line) {
    char x[160], y[160];

    int all_builtin = 1;
    for (int i = 0; i < nc; i++)
        if (!(c[i]->scope && c[i]->scope->kind == SCOPE_BUILTIN)) all_builtin = 0;
    if (all_builtin) return NULL;                 /* println, listOf ...: signature unknown */

    Symbol *app[MAX_CAND]; int nap = 0;
    int bad_idx = -1, arity_fail = 0;
    for (int i = 0; i < nc; i++) {
        if (!arity_ok(c[i], na)) { arity_fail++; continue; }
        int bad = -1;
        if (args_ok(c[i], at, an, na, &bad)) app[nap++] = c[i];
        else bad_idx = bad;
    }

    if (nap == 1) return app[0]->type;
    if (nap > 1) {
        for (int i = 0; i < nap; i++) {
            int best = 1;
            for (int j = 0; j < nap && best; j++)
                if (i != j && !more_specific(app[i], app[j])) best = 0;
            if (best) return app[i]->type;
        }
        sem_error(line, "overload resolution ambiguity for call to '%s' (%d applicable candidates).", name, nap);
        return NULL;
    }

    if (nc == 1) {
        int va; int np = param_count(c[0], &va);
        if (arity_fail) {
            sem_error(line, "%s arguments in call to '%s' (expected %d, found %d).",
                      na > np ? "too many" : "too few", name, np, na);
        } else if (bad_idx >= 0) {
            Symbol *p = c[0]->params;
            for (int k = 0; k < bad_idx && p && p->next; k++) p = p->next;
            sem_error(line, "type mismatch in argument %d of call to '%s': expected '%s' but found '%s'.",
                      bad_idx + 1, name, ts(p ? p->type : NULL, x), ts(at[bad_idx], y));
        }
    } else {
        sem_error(line, "none of the %d overloads of '%s' is applicable to this call.", nc, name);
    }
    return NULL;
}

static int is_safe_nav(ASTNode *n) {
    return (n->type_name && strcmp(n->type_name, "?.") == 0) ||
           (n->str_val && strcmp(n->str_val, "?.") == 0);
}

static void check_private(Symbol *m, const char *owner, int line) {
    if (m && (m->flags & MODF_PRIVATE) && (!cur_class || strcmp(cur_class, owner) != 0))
        sem_error(line, "cannot access '%s': it is private in '%s'.", m->name, owner);
}

static void check_nullable_receiver(Type *ot, ASTNode *n, const char *member) {
    if (is_nullable(ot) && !is_safe_nav(n)) {
        char b[160];
        sem_error(n->line, "only safe (?.) or non-null asserted (!!.) calls are allowed on a nullable receiver of type '%s' (member '%s').",
                  ts(ot, b), member);
    }
}

static Type *check_call(ASTNode *n) {
    if (n->child_count == 0) return NULL;
    ASTNode *callee = n->children[0];
    ASTNode *args = (n->child_count > 1 && n->children[1]->type == NODE_ARG_LIST) ? n->children[1] : NULL;
    int na = args ? (int)args->child_count : 0;

    Type **at = (Type **)calloc(na ? na : 1, sizeof(Type *));
    ASTNode **an = (ASTNode **)calloc(na ? na : 1, sizeof(ASTNode *));
    if (!at || !an) { fprintf(stderr, "Fatal: out of memory\n"); exit(1); }

    Symbol *cands[MAX_CAND]; int nc = 0;
    const char *fname = NULL;
    Type *result = NULL;
    int safe = 0;
    Type *recv = NULL;

    if (callee->type == NODE_MEMBER_EXPR && callee->child_count > 0) {
        recv = visit(callee->children[0]);                 /* receiver first (spec 8.21.4) */
        fname = callee->name;
        safe = is_safe_nav(callee);
        if (recv) check_nullable_receiver(recv, callee, fname ? fname : "?");
    }
    for (int i = 0; i < na; i++) { an[i] = args->children[i]; at[i] = visit(an[i]); }

    if (callee->type == NODE_IDENT_EXPR && callee->name) {
        fname = callee->name;
        nc = collect_funs(fname, cands);
        if (nc) result = resolve_call(fname, cands, nc, at, an, na, n->line);
        else {
            Symbol *s = find_symbol(fname);
            if (s && (s->kind == SYM_CLASS)) result = T(fname);          /* constructor call */
        }
    } else if (callee->type == NODE_MEMBER_EXPR && fname && recv) {
        Type *base = non_null(recv);
        if (base && base->kind == TYPE_BASE && is_user_class(base->name)) {
            Scope *cs = find_class_scope(base->name);
            nc = collect_in_scope(cs, fname, cands, 0);
            if (nc) {
                result = resolve_call(fname, cands, nc, at, an, na, n->line);
                if (cands[0]) check_private(cands[0], base->name, n->line);
            }                                                      /* else: maybe an extension */
        }
        if (result && safe) result = create_nullable_type(result);
    } else if (callee->type != NODE_MEMBER_EXPR) {
        visit(callee);
    }
    free(at); free(an);
    return result;
}

/* ----------------------------------------------------------------------
 *  Property access / indexing
 * -------------------------------------------------------------------- */
static Type *element_type_of(Type *t) {
    Type *b = non_null(t);
    if (!b || b->kind != TYPE_BASE) return NULL;
    if (is_base_named(b, "String")) return T("Char");
    if (is_base_named(b, "IntArray")) return T("Int");
    if (b->type_args && b->type_args->type &&
        (is_base_named(b, "Array") || is_base_named(b, "List") || is_base_named(b, "MutableList") ||
         is_base_named(b, "Set") || is_base_named(b, "MutableSet")))
        return b->type_args->type;
    return NULL;
}

static Type *check_member_ex(ASTNode *n, Type **owner_out) {
    if (owner_out) *owner_out = NULL;
    if (n->child_count == 0 || !n->name) return NULL;
    Type *ot = visit(n->children[0]);
    if (owner_out) *owner_out = ot;
    if (!ot) return NULL;
    check_nullable_receiver(ot, n, n->name);

    Type *base = non_null(ot);
    Type *res = NULL;
    if (base && base->kind == TYPE_BASE) {
        if (is_user_class(base->name)) {
            Symbol *m = scope_find(find_class_scope(base->name), n->name, 0);
            if (m) { check_private(m, base->name, n->line); res = m->type; }
        } else if (!strcmp(n->name, "length") && is_base_named(base, "String")) res = T("Int");
        else if (!strcmp(n->name, "size") && (is_base_named(base, "Array") || is_base_named(base, "IntArray") ||
                 is_base_named(base, "List") || is_base_named(base, "MutableList") ||
                 is_base_named(base, "Set") || is_base_named(base, "Map"))) res = T("Int");
    }
    if (res && is_safe_nav(n) && !is_nullable(res)) res = create_nullable_type(res);
    return res;
}

static Type *check_member(ASTNode *n) { return check_member_ex(n, NULL); }

static Type *check_index(ASTNode *n) {
    if (n->child_count < 2) return NULL;
    Type *at = visit(n->children[0]);
    Type *it = visit(n->children[1]);
    char b[160];
    if (is_nullable(at))
        sem_error(n->line, "indexing a nullable receiver of type '%s' is not allowed.", ts(at, b));
    Type *base = non_null(at);
    int arrayish = base && (is_base_named(base, "Array") || is_base_named(base, "IntArray") ||
                            is_base_named(base, "List") || is_base_named(base, "MutableList") ||
                            is_base_named(base, "String"));
    if (arrayish && it && !is_nothing(it) && !is_base_named(it, "Int"))
        sem_error(n->line, "index must be of type Int but found '%s'.", ts(it, b));
    if (base && is_base_named(base, "Map") && base->type_args && base->type_args->next && base->type_args->next->type)
        return create_nullable_type(base->type_args->next->type);
    return element_type_of(at);
}

/* ----------------------------------------------------------------------
 *  Assignments
 * -------------------------------------------------------------------- */
static void check_assignable_target(ASTNode *lhs, int line, Type *owner) {
    if (lhs->type == NODE_IDENT_EXPR && lhs->name) {
        Symbol *s = find_symbol(lhs->name);
        if (s && (s->kind == SYM_VAL || s->kind == SYM_PARAM) && (s->kind == SYM_PARAM || (s->flags & SEM_HAS_INIT)))
            sem_error(line, "%s '%s' cannot be reassigned.", s->kind == SYM_PARAM ? "parameter" : "val", lhs->name);
        else if (s && (s->kind == SYM_FUNCTION || class_kind(s->kind)))
            sem_error(line, "'%s' is not a variable and cannot be assigned.", lhs->name);
    } else if (lhs->type == NODE_MEMBER_EXPR && lhs->child_count > 0 && lhs->name) {
        /* owner type was already computed by check_member_ex */
        Type *base = non_null(owner);
        if (base && base->kind == TYPE_BASE && is_user_class(base->name)) {
            Symbol *m = scope_find(find_class_scope(base->name), lhs->name, 0);
            if (m && m->kind == SYM_VAL && (m->flags & SEM_HAS_INIT))
                sem_error(line, "val '%s' cannot be reassigned.", lhs->name);
        }
    } else if (lhs->type != NODE_INDEX_EXPR) {
        sem_error(line, "left side of the assignment is not assignable.");
    }
}

static Type *check_assign(ASTNode *n) {
    if (n->child_count < 2) return NULL;
    ASTNode *lhs = n->children[0], *rhs = n->children[1];
    const char *op = n->name ? n->name : "=";

    Type *owner = NULL;
    Type *lt = (lhs->type == NODE_MEMBER_EXPR) ? check_member_ex(lhs, &owner) : visit(lhs);
    Type *rt = visit(rhs);
    check_assignable_target(lhs, n->line, owner);

    char x[160], y[160];
    if (!strcmp(op, "=")) {
        if (lt && rt && !assignable(lt, rhs, rt)) {
            if (is_nullable(rt) && is_nothing(rt->inner))
                sem_error(n->line, "null cannot be a value of non-null type '%s'.", ts(lt, x));
            else
                sem_error(n->line, "type mismatch: inferred type is '%s' but '%s' was expected.", ts(rt, y), ts(lt, x));
        }
    } else if (lt && rt) {
        char bop[2] = { op[0], '\0' };
        Type *res = arith_result(bop, lt, rt, n->line);
        if (res && !subtype(res, lt))
            sem_error(n->line, "type mismatch: '%s' %s '%s' has type '%s' which is not assignable to '%s'.",
                      ts(lt, x), op, ts(rt, y), ts(res, x), ts(lt, y));
    }
    if (lhs->type == NODE_IDENT_EXPR && lhs->name) kill_nonnull(lhs->name);
    return NULL;
}

/* ----------------------------------------------------------------------
 *  Declarations
 * -------------------------------------------------------------------- */
static int collect_params(ASTNode *fn, ASTNode **out, int max) {
    int n = 0;
    for (size_t i = 0; i < fn->child_count; i++) {
        ASTNode *c = fn->children[i];
        if (c->type == NODE_PARAM_LIST) {
            for (size_t j = 0; j < c->child_count && n < max; j++)
                if (c->children[j]->type == NODE_PARAM) out[n++] = c->children[j];
        } else if (c->type == NODE_PARAM && n < max) out[n++] = c;
    }
    return n;
}

static ASTNode *fun_body(ASTNode *fn) {
    ASTNode *body = NULL;
    for (size_t i = 0; i < fn->child_count; i++)
        if (fn->children[i]->type != NODE_PARAM_LIST && fn->children[i]->type != NODE_PARAM)
            body = fn->children[i];
    return body;
}

static void declare_local_fun(ASTNode *n) {
    ASTNode *ps[64]; int np = collect_params(n, ps, 64);
    Symbol *params = NULL; int defaults = 0;
    for (int i = 0; i < np; i++) {
        Symbol *p = create_symbol(ps[i]->name ? ps[i]->name : "_", parse_type(ps[i]->type_name), SYM_PARAM, 0);
        if (ps[i]->int_val) defaults = 1;
        params = append_symbol(params, p);
    }
    Symbol *f = create_symbol(n->name, parse_type(n->type_name), SYM_FUNCTION, defaults ? SEM_DEFAULTS : 0);
    f->params = params; f->line = n->line;
    f->next = env ? env->head : NULL;
    if (env) env->head = f;
}

static void visit_fun(ASTNode *n) {
    ASTNode *ps[64]; int np = collect_params(n, ps, 64);
    ASTNode *body = fun_body(n);

    if (fun_depth > 0 && n->name) declare_local_fun(n);

    Type *s_ret = cur_ret; int s_known = cur_ret_known, s_loop = loop_depth, s_nn = nn_n;
    push_env();
    for (int i = 0; i < np; i++) {
        Type *pt = parse_type(ps[i]->type_name);
        if (ps[i]->name) declare_local(ps[i]->name, pt, SYM_PARAM, SEM_HAS_INIT, ps[i]->line);
    }

    Type *ret = parse_type(n->type_name);
    int block_body = body && (body->type == NODE_BLOCK || body->type == NODE_STMT_LIST);
    if (!ret && block_body) ret = T("Unit");
    cur_ret = ret; cur_ret_known = (ret != NULL);
    loop_depth = 0; fun_depth++;

    if (body) {
        Type *bt = visit(body);
        if (block_body) {
            if (ret && !is_base_named(ret, "Unit") && !is_nothing(ret) && !always_jumps(body, 0))
                sem_error(n->line, "function '%s' needs a 'return' (block body with non-Unit return type).",
                          n->name ? n->name : "?");
        } else if (ret && bt && !assignable(ret, body, bt)) {
            char a[160], b[160];
            sem_error(n->line, "type mismatch: expression body has type '%s' but '%s' was expected.", ts(bt, a), ts(ret, b));
        }
    }
    fun_depth--;
    pop_env();
    cur_ret = s_ret; cur_ret_known = s_known; loop_depth = s_loop; nn_n = s_nn;
}

static void visit_var_decl(ASTNode *n) {
    Type *declared = parse_type(n->type_name);
    Type *it = NULL;
    int has_init = n->child_count > 0;
    char a[160], b[160];

    if (has_init) {
        ASTNode *init = n->children[0];
        it = visit(init);
        if (declared && it && !assignable(declared, init, it)) {
            if (is_nullable(it) && is_nothing(it->inner))
                sem_error(n->line, "null cannot be a value of non-null type '%s'.", ts(declared, a));
            else
                sem_error(n->line, "type mismatch: inferred type is '%s' but '%s' was expected.", ts(it, a), ts(declared, b));
        }
    } else if (!declared) {
        sem_error(n->line, "property '%s' must either have a type annotation or be initialized.", n->name ? n->name : "?");
    }

    Type *final_type = declared ? declared : it;
    if (!n->name) return;

    if (fun_depth > 0) {                                   /* local variable */
        SymbolKind k = (n->is_mutable == 0) ? SYM_VAL : SYM_VAR;
        declare_local(n->name, final_type, k, has_init ? SEM_HAS_INIT : 0, n->line);
    } else {                                               /* top-level / member */
        Scope *sc = cur_class ? find_class_scope(cur_class) : gscope;
        Symbol *s = scope_find(sc, n->name, 0);
        if (s && !s->type) s->type = final_type;           /* fill the inferred type */
    }
}

static void visit_classifier(ASTNode *n) {
    const char *s_class = cur_class; int s_fun = fun_depth, s_loop = loop_depth, s_nn = nn_n;
    Type *s_ret = cur_ret; int s_known = cur_ret_known;
    cur_class = n->name; fun_depth = 0; loop_depth = 0;
    push_env();

    /* plain constructor parameters (no val/var) live in the ctor scope */
    Symbol *csym = class_symbol(n->name);
    if (csym && csym->scope)
        for (Scope *sc = csym->scope->first_child; sc; sc = sc->next_sibling)
            if (sc->kind == SCOPE_CTOR && strcmp(sc->name, n->name) == 0)
                for (Symbol *p = sc->head; p; p = p->next)
                    if (p->kind == SYM_PARAM) declare_local(p->name, p->type, SYM_PARAM, SEM_HAS_INIT, p->line);
    for (size_t i = 0; i < n->child_count; i++) visit(n->children[i]);

    pop_env();
    cur_class = s_class; fun_depth = s_fun; loop_depth = s_loop; nn_n = s_nn;
    cur_ret = s_ret; cur_ret_known = s_known;
}

/* parser encodes  when  as NODE_IF_STMT named "when":
 *   children = [subject]?  +  STMT_LIST of entries
 *   entry    = BLOCK{ ARG_LIST(conditions), body }   or   BLOCK named "else"{ body } */
static Type *check_when(ASTNode *n) {
    ASTNode *subject = NULL, *entries = NULL;
    if (n->child_count >= 2) { subject = n->children[0]; entries = n->children[1]; }
    else if (n->child_count == 1) entries = n->children[0];

    Type *st = subject ? visit(subject) : NULL;
    Type *res = NULL; int first = 1, has_else = 0;
    char x[160], y[160];

    for (size_t i = 0; entries && i < entries->child_count; i++) {
        ASTNode *e = entries->children[i], *conds = NULL, *body = NULL;
        if (e->name && !strcmp(e->name, "else")) { has_else = 1; body = e->child_count ? e->children[0] : NULL; }
        else {
            if (e->child_count > 0) conds = e->children[0];
            if (e->child_count > 1) body = e->children[1];
        }
        int save = nn_n;
        for (size_t k = 0; conds && conds->type == NODE_ARG_LIST && k < conds->child_count; k++) {
            ASTNode *cn = conds->children[k];
            Type *ct = visit(cn);
            if (!subject) { require_bool(ct, cn->line, "when"); continue; }
            if (st && ct) {
                Type *a = non_null(st), *b = non_null(ct);
                long long v;
                int lit_ok = is_int_lit(cn, &v) && is_integral(a);
                if (!lit_ok && is_prim(a) && is_prim(b) && strcmp(a->name, b->name) != 0)
                    sem_error(cn->line, "when condition of type '%s' is incompatible with the subject of type '%s'.",
                              ts(ct, x), ts(st, y));
            }
        }
        Type *bt = body ? visit(body) : NULL;
        nn_n = save;
        res = first ? bt : lub(res, bt);
        first = 0;
    }
    return has_else ? res : T("Unit");
}

/* ----------------------------------------------------------------------
 *  Main visitor: returns the type of an expression (NULL = unknown / none)
 * -------------------------------------------------------------------- */
static Type *visit_children_last(ASTNode *n) {
    Type *last = NULL;
    for (size_t i = 0; i < n->child_count; i++) last = visit(n->children[i]);
    return last;
}

static Type *visit(ASTNode *n) {
    if (!n) return NULL;
    char a[160], b[160];

    switch (n->type) {

    case NODE_PROGRAM: case NODE_DECL_LIST: case NODE_ARG_LIST: case NODE_PARAM_LIST:
        visit_children_last(n);
        return NULL;

    case NODE_BLOCK: case NODE_STMT_LIST: {
        int save = nn_n;
        push_env();
        Type *last = NULL;
        for (size_t i = 0; i < n->child_count; i++) last = visit(n->children[i]);
        pop_env();
        nn_n = save;
        return last;
    }
    case NODE_EXPR_STMT:
        return visit_children_last(n);

    case NODE_CLASS_DECL: case NODE_INTERFACE_DECL: case NODE_OBJECT_DECL:
        visit_classifier(n);
        return NULL;

    case NODE_FUN_DECL:
        visit_fun(n);
        return NULL;

    case NODE_PARAM:
        visit_children_last(n);
        return NULL;

    case NODE_VAR_DECL:
        visit_var_decl(n);
        return NULL;

    case NODE_ASSIGN_STMT:
        return check_assign(n);

    case NODE_RETURN_STMT: {
        Type *t = n->child_count > 0 ? visit(n->children[0]) : T("Unit");
        if (fun_depth == 0) { sem_error(n->line, "'return' is not allowed here (outside of a function)."); return NULL; }
        if (cur_ret_known && cur_ret) {
            if (n->child_count == 0) {
                if (!is_base_named(cur_ret, "Unit"))
                    sem_error(n->line, "'return' without a value in a function that returns '%s'.", ts(cur_ret, a));
            } else if (is_base_named(cur_ret, "Unit")) {
                sem_error(n->line, "a function with Unit return type cannot return a value.");
            } else if (t && !assignable(cur_ret, n->children[0], t)) {
                sem_error(n->line, "type mismatch in return: inferred type is '%s' but '%s' was expected.", ts(t, a), ts(cur_ret, b));
            }
        }
        return T("Nothing");
    }

    case NODE_IF_STMT: {
        if (n->name && !strcmp(n->name, "when")) return check_when(n);
        if (n->child_count == 0) return NULL;
        Type *c = visit(n->children[0]);
        require_bool(c, n->line, "if");
        int save = nn_n;
        Type *tt = NULL, *et = NULL;
        int has_else = n->child_count > 2;

        extract_facts(n->children[0], 1);
        if (n->child_count > 1) tt = visit(n->children[1]);
        nn_n = save;
        if (has_else) {
            extract_facts(n->children[0], 0);
            et = visit(n->children[2]);
            nn_n = save;
        } else if (n->child_count > 1 && always_jumps(n->children[1], 1)) {
            extract_facts(n->children[0], 0);       /* if (x == null) return  => x != null afterwards */
        }
        if (!has_else) return T("Unit");
        if (n->children[1] && always_jumps(n->children[1], 1)) return et;
        if (n->children[2] && always_jumps(n->children[2], 1)) return tt;
        return lub(tt, et);
    }

    case NODE_WHILE_STMT: {
        if (n->child_count < 2) return NULL;
        require_bool(visit(n->children[0]), n->line, "while");
        loop_depth++; visit(n->children[1]); loop_depth--;
        return NULL;
    }
    case NODE_DO_WHILE_STMT: {
        if (n->child_count < 2) return NULL;
        loop_depth++; visit(n->children[0]); loop_depth--;
        require_bool(visit(n->children[1]), n->line, "do-while");
        return NULL;
    }
    case NODE_FOR_STMT: {
        Type *it = n->child_count > 0 ? visit(n->children[0]) : NULL;
        Type *elem = NULL;
        Type *bt = non_null(it);
        if (bt) {
            if (is_base_named(bt, "IntRange")) elem = T("Int");
            else if (is_base_named(bt, "LongRange")) elem = T("Long");
            else if (is_base_named(bt, "CharRange")) elem = T("Char");
            else elem = element_type_of(bt);
        }
        if (is_nullable(it))
            sem_error(n->line, "cannot iterate over a nullable value of type '%s'.", ts(it, a));
        Type *declared = parse_type(n->type_name);
        if (declared && elem && !subtype(elem, declared))
            sem_error(n->line, "loop variable type '%s' does not match element type '%s'.", ts(declared, a), ts(elem, b));
        push_env();
        if (n->name) declare_local(n->name, declared ? declared : elem, SYM_VAL, SEM_HAS_INIT, n->line);
        loop_depth++;
        if (n->child_count > 1) visit(n->children[1]);
        loop_depth--;
        pop_env();
        return NULL;
    }
    case NODE_BREAK_STMT: case NODE_CONTINUE_STMT:
        if (loop_depth == 0)
            sem_error(n->line, "'%s' is only allowed inside a loop.", n->type == NODE_BREAK_STMT ? "break" : "continue");
        return T("Nothing");

    case NODE_THROW_STMT: {
        Type *t = n->child_count > 0 ? visit(n->children[0]) : NULL;
        if (t && !subtype(t, T("Throwable")))
            sem_error(n->line, "type mismatch: inferred type is '%s' but 'Throwable' was expected.", ts(t, a));
        return T("Nothing");
    }

    case NODE_TRY_STMT: {
        Type *res = NULL; int first = 1;
        for (size_t i = 0; i < n->child_count; i++) {
            Type *t = visit(n->children[i]);
            if (n->children[i]->type == NODE_CATCH_CLAUSE || first) {
                res = first ? t : lub(res, t);
                first = 0;
            }
        }
        return res;
    }
    case NODE_CATCH_CLAUSE: {
        Type *et = parse_type(n->type_name);
        if (et && !subtype(et, T("Throwable")))
            sem_error(n->line, "catch parameter type '%s' must be a subtype of Throwable.", ts(et, a));
        int save = nn_n;
        push_env();
        if (n->name) declare_local(n->name, et, SYM_VAL, SEM_HAS_INIT, n->line);
        Type *last = visit_children_last(n);
        pop_env();
        nn_n = save;
        return last;
    }

    case NODE_BINARY_EXPR: return check_binary(n);

    case NODE_UNARY_EXPR: {
        if (n->child_count < 1) return NULL;
        const char *op = n->name ? n->name : "";
        Type *t = visit(n->children[0]);

        if (!strcmp(op, "!")) { require_bool(t, n->line, "!"); return T("Boolean"); }
        if (!strcmp(op, "!!")) {
            if (t && !is_nullable(t) && !is_nothing(t))
                sem_warn(n->line, "unnecessary non-null assertion (!!) on a non-null type '%s'.", ts(t, a));
            return non_null(t);
        }
        if (!strcmp(op, "-") || !strcmp(op, "+")) {
            if (t && is_prim(non_null(t)) && !is_numeric_type(t))
                sem_error(n->line, "unary '%s' cannot be applied to '%s'.", op, ts(t, a));
            else if (t && is_nullable(t) && is_numeric_type(t))
                sem_error(n->line, "unary '%s' cannot be applied to nullable type '%s'.", op, ts(t, a));
            return t;
        }
        if (!strncmp(op, "++", 2) || !strncmp(op, "--", 2)) {
            check_assignable_target(n->children[0], n->line, NULL);
            if (t && !is_numeric_type(t) && is_prim(non_null(t)))
                sem_error(n->line, "'%.2s' cannot be applied to '%s'.", op, ts(t, a));
            return t;
        }
        return NULL;
    }

    case NODE_CALL_EXPR:   return check_call(n);
    case NODE_MEMBER_EXPR: return check_member(n);
    case NODE_INDEX_EXPR:  return check_index(n);

    case NODE_IDENT_EXPR: {
        if (!n->name) return NULL;
        if (!strcmp(n->name, "this")) return cur_class ? T(cur_class) : NULL;
        Symbol *s = find_symbol(n->name);
        if (!s) return NULL;                    /* unresolved: symbol_table.c reports it */
        if (s->kind == SYM_OBJECT) return T(s->name);
        if (s->kind != SYM_VAL && s->kind != SYM_VAR && s->kind != SYM_PARAM) return NULL;
        if (is_nullable(s->type) && is_nonnull(n->name)) return s->type->inner;   /* smart cast */
        return s->type;
    }

    case NODE_INT_LITERAL:
        if (n->type_name) return T(n->type_name);                 /* 5L */
        return (n->int_val > 2147483647LL || n->int_val < -2147483648LL) ? T("Long") : T("Int");
    case NODE_FLOAT_LITERAL:  return T(n->type_name ? n->type_name : "Double");   /* 1.5f */
    case NODE_STRING_LITERAL: return T(n->type_name ? n->type_name : "String");   /* 'c' -> Char */
    case NODE_BOOL_LITERAL:   return T("Boolean");
    case NODE_NULL_LITERAL:   return create_nullable_type(T("Nothing"));

    default:
        return visit_children_last(n);
    }
}

/* ----------------------------------------------------------------------
 *  Pre-scan: facts needed before the bodies are visited
 *   - which top-level / member val have an initializer (reassign check)
 *   - which functions have default parameters (arity check)
 * -------------------------------------------------------------------- */
static int body_declares(ASTNode *n, const char *name) {
    for (size_t i = 0; n && i < n->child_count; i++) {
        ASTNode *c = n->children[i];
        if (c->type == NODE_VAR_DECL && c->name && !strcmp(c->name, name)) return 1;
        if (c->type == NODE_DECL_LIST && body_declares(c, name)) return 1;
    }
    return 0;
}

static void prescan(ASTNode *n, Scope *sc) {
    if (!n || !sc) return;
    for (size_t i = 0; i < n->child_count; i++) {
        ASTNode *c = n->children[i];
        switch (c->type) {
        case NODE_VAR_DECL:
            if (c->name && c->child_count > 0) {
                Symbol *s = scope_find(sc, c->name, 0);
                if (s) s->flags |= SEM_HAS_INIT;
            }
            break;
        case NODE_FUN_DECL: {
            ASTNode *ps[64]; int np = collect_params(c, ps, 64), defaults = 0;
            for (int k = 0; k < np; k++) if (ps[k]->int_val) defaults = 1;
            if (defaults && c->name)
                for (Symbol *s = sc->head; s; s = s->next) {
                    int va; 
                    if (s->kind == SYM_FUNCTION && !strcmp(s->name, c->name) && param_count(s, &va) == np)
                        s->flags |= SEM_DEFAULTS;
                }
            break;
        }
        case NODE_CLASS_DECL: case NODE_INTERFACE_DECL: case NODE_OBJECT_DECL: {
            Scope *cs = find_class_scope(c->name);
            if (cs) {
                /* a val/var that no property declaration in the body defines
                   comes from the primary constructor => it is initialized */
                for (Symbol *m = cs->head; m; m = m->next)
                    if ((m->kind == SYM_VAL || m->kind == SYM_VAR) && !body_declares(c, m->name))
                        m->flags |= SEM_HAS_INIT;
                prescan(c, cs);
            }
            break;
        }
        case NODE_DECL_LIST: case NODE_BLOCK: case NODE_STMT_LIST: case NODE_PROGRAM:
            prescan(c, sc);
            break;
        default: break;
        }
    }
}

/* ----------------------------------------------------------------------
 *  Entry point
 * -------------------------------------------------------------------- */
void check_semantics(ASTNode *root) {
    if (!root) return;
    Scope *sc = current_scope();
    while (sc && sc->kind != SCOPE_GLOBAL && sc->parent) sc = sc->parent;
    gscope = sc;

    env = NULL; cur_class = NULL; cur_ret = NULL; cur_ret_known = 0;
    fun_depth = 0; loop_depth = 0; nn_n = 0;

    prescan(root, gscope);
    visit(root);
}

/* ----------------------------------------------------------------------
 *  Sizes / offsets (used by the old IR code)
 * -------------------------------------------------------------------- */
int get_type_size(const Type *t) {
    if (!t) return 8;
    if (t->kind == TYPE_NULLABLE || t->kind == TYPE_FUNCTION) return 8;
    if (is_base_named(t, "Byte") || is_base_named(t, "Boolean")) return 1;
    if (is_base_named(t, "Short") || is_base_named(t, "Char")) return 2;
    if (is_base_named(t, "Int") || is_base_named(t, "Float")) return 4;
    return 8;
}

/* offset of a property inside its class = sum of the sizes before it */
int get_member_offset(const Type *owner_type, const char *member_name) {
    if (!owner_type || !member_name) return -1;
    if (owner_type->kind == TYPE_NULLABLE) owner_type = owner_type->inner;
    if (!owner_type || owner_type->kind != TYPE_BASE) return -1;
    Scope *cs = find_class_scope(owner_type->name);
    if (!cs) return -1;
    int off = 0;
    for (Symbol *s = cs->head; s; s = s->next) {
        if (s->kind != SYM_VAL && s->kind != SYM_VAR) continue;
        if (strcmp(s->name, member_name) == 0) return off;
        off += get_type_size(s->type);
    }
    return -1;
}
