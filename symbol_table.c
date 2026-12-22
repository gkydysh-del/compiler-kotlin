#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"

extern int line_count;            /* defined in the lexer */

int semantic_errors   = 0;
int semantic_warnings = 0;

static Scope *global_scope  = NULL;
static Scope *builtin_scope = NULL;
static Scope *cur_scope     = NULL;

/* ----------------------------------------------------------------------
 *  small helpers
 * -------------------------------------------------------------------- */
static int current_decl_line = 0;

void set_decl_line(int line) {
    current_decl_line = line;
} 

static void *xmalloc(size_t n) {
    void *p = calloc(1, n);
    if (!p) { fprintf(stderr, "Fatal: out of memory\n"); exit(1); }
    return p;
}

static char *xstrdup(const char *s) {
    char *p = strdup(s ? s : "");
    if (!p) { fprintf(stderr, "Fatal: out of memory\n"); exit(1); }
    return p;
}

static void append_str(char *buf, int size, const char *s) {
    int len = (int)strlen(buf);
    if (len + 1 < size) strncat(buf, s, size - len - 1);
}

/* ----------------------------------------------------------------------
 *  Types
 * -------------------------------------------------------------------- */
Type *create_base_type(const char *name, TypeList *type_args) {
    Type *t = xmalloc(sizeof(Type));
    t->kind = TYPE_BASE;
    t->name = xstrdup(name);
    t->type_args = type_args;
    return t;
}

Type *create_nullable_type(Type *inner) {
    Type *t = xmalloc(sizeof(Type));
    t->kind = TYPE_NULLABLE;
    t->inner = inner;
    return t;
}

Type *create_function_type(TypeList *params, Type *ret) {
    Type *t = xmalloc(sizeof(Type));
    t->kind = TYPE_FUNCTION;
    t->fn_params = params;
    t->fn_return = ret;
    return t;
}

/* a.b.C  -> one base type named "a.b.C" */
Type *qualify_type(Type *outer, const char *name, TypeList *args) {
    char buf[256];
    snprintf(buf, sizeof buf, "%s.%s", outer->name ? outer->name : "?", name);
    return create_base_type(buf, args);
}

TypeList *typelist_append(TypeList *list, Type *t) {
    TypeList *n = xmalloc(sizeof(TypeList));
    n->type = t;
    if (!list) return n;
    TypeList *p = list;
    while (p->next) p = p->next;
    p->next = n;
    return list;
}

void type_to_string(Type *t, char *buf, int size) {
    if (!t) { append_str(buf, size, "<inferred>"); return; }
    switch (t->kind) {
    case TYPE_BASE:
        append_str(buf, size, t->name);
        if (t->type_args) {
            append_str(buf, size, "<");
            for (TypeList *l = t->type_args; l; l = l->next) {
                type_to_string(l->type, buf, size);
                if (l->next) append_str(buf, size, ", ");
            }
            append_str(buf, size, ">");
        }
        break;
    case TYPE_NULLABLE:
        type_to_string(t->inner, buf, size);
        append_str(buf, size, "?");
        break;
    case TYPE_FUNCTION:
        append_str(buf, size, "(");
        for (TypeList *l = t->fn_params; l; l = l->next) {
            type_to_string(l->type, buf, size);
            if (l->next) append_str(buf, size, ", ");
        }
        append_str(buf, size, ") -> ");
        type_to_string(t->fn_return, buf, size);
        break;
    }
}

void print_type(Type *t) {
    char buf[256] = "";
    type_to_string(t, buf, sizeof buf);
    printf("%s", buf);
}

/* ----------------------------------------------------------------------
 *  Symbols
 * -------------------------------------------------------------------- */
Symbol *create_symbol(const char *name, Type *type, SymbolKind kind, int flags) {
    Symbol *s = xmalloc(sizeof(Symbol));
    s->name  = xstrdup(name);
    s->type  = type;
    s->kind  = kind;
    s->flags = flags;
    s->line  = line_count;
    return s;
}

Symbol *append_symbol(Symbol *list, Symbol *s) {
    if (!list) return s;
    Symbol *p = list;
    while (p->next) p = p->next;
    p->next = s;
    return list;
}

/* "(Int,String)" - used to compare function signatures */
static void signature_of(Symbol *params, char *buf, int size) {
    buf[0] = '\0';
    append_str(buf, size, "(");
    for (Symbol *p = params; p; p = p->next) {
        type_to_string(p->type, buf, size);
        if (p->next) append_str(buf, size, ",");
    }
    append_str(buf, size, ")");
}

static const char *kind_name(SymbolKind k) {
    switch (k) {
    case SYM_VAL:       return "val";
    case SYM_VAR:       return "var";
    case SYM_PARAM:     return "param";
    case SYM_FUNCTION:  return "fun";
    case SYM_CLASS:     return "class";
    case SYM_INTERFACE: return "interface";
    case SYM_OBJECT:    return "object";
    }
    return "?";
}

static const char *scope_kind_name(ScopeKind k) {
    switch (k) {
    case SCOPE_BUILTIN:  return "builtin";
    case SCOPE_GLOBAL:   return "global";
    case SCOPE_CTOR:     return "constructor-params";
    case SCOPE_CLASS:    return "class-body";
    case SCOPE_FUNCTION: return "function-params";
    case SCOPE_BLOCK:    return "block";
    }
    return "?";
}

/* Common insertion: redeclaration / conflicting-overload check */
static Symbol *insert_node(Symbol *s) {
    if (!cur_scope) return NULL;

    for (Symbol *e = cur_scope->head; e; e = e->next) {
        if (strcmp(e->name, s->name) != 0) continue;

        int e_fun = (e->kind == SYM_FUNCTION);
        int s_fun = (s->kind == SYM_FUNCTION);
        if (e_fun != s_fun) continue;       /* val x  and  fun x  can coexist */

        if (s_fun) {
            char a[256], b[256];
            signature_of(e->params, a, sizeof a);
            signature_of(s->params, b, sizeof b);
            if (strcmp(a, b) == 0) {
                fprintf(stderr,
                    "Semantic Error (line %d): conflicting overloads: "
                    "function '%s%s' is already declared in this scope "
                    "(line %d).\n", line_count, s->name, b, e->line);
                semantic_errors++;
                return NULL;
            }
        } else {
            fprintf(stderr,
                "Semantic Error (line %d): redeclaration of '%s' "
                "(first declared on line %d).\n",
                line_count, s->name, e->line);
            semantic_errors++;
            return NULL;
        }
    }

    s->scope = cur_scope;
    s->next  = NULL;
    if (cur_scope->tail) cur_scope->tail->next = s;
    else                 cur_scope->head = s;
    cur_scope->tail = s;
    return s;
}

Symbol *insert_symbol(const char *name, Type *type, SymbolKind kind, int flags) {
    return insert_node(create_symbol(name, type, kind, flags));
}

Symbol *declare_function(const char *name, Symbol *params, Type *ret, int flags) {
    Symbol *f = create_symbol(name, ret, SYM_FUNCTION, flags);
    f->params = params;                 /* type field = return type */
    return insert_node(f);
}

Symbol *lookup_symbol_current_scope(const char *name) {
    if (!cur_scope) return NULL;
    for (Symbol *s = cur_scope->head; s; s = s->next)
        if (strcmp(s->name, name) == 0) return s;
    return NULL;
}

/* Search from the current scope up through the linked (parent) scopes */
Symbol *lookup_symbol(const char *name) {
    for (Scope *sc = cur_scope; sc; sc = sc->parent)
        for (Symbol *s = sc->head; s; s = s->next)
            if (strcmp(s->name, name) == 0) return s;
    return NULL;
}

/* ----------------------------------------------------------------------
 *  Scopes
 * -------------------------------------------------------------------- */
Scope *current_scope(void) { return cur_scope; }

Scope *enter_scope(ScopeKind kind, const char *name) {
    Scope *sc = xmalloc(sizeof(Scope));
    sc->kind   = kind;
    sc->name   = xstrdup(name);
    sc->parent = cur_scope;
    sc->level  = cur_scope ? cur_scope->level + 1 : 0;
    if (cur_scope) {                    /* keep every scope for the final dump */
        if (cur_scope->last_child) cur_scope->last_child->next_sibling = sc;
        else                       cur_scope->first_child = sc;
        cur_scope->last_child = sc;
    }
    cur_scope = sc;
    return sc;
}

void leave_scope(void) {
    /* never leave the global scope (the built-in scope is above it) */
    if (cur_scope && cur_scope != global_scope && cur_scope->parent)
        cur_scope = cur_scope->parent;
}

void add_parameters_to_scope(Symbol *params) {
    for (Symbol *p = params; p; p = p->next)
        insert_symbol(p->name, p->type, p->kind, p->flags);
}

void enter_class_scopes(const char *name, Symbol *ctor_params) {
    enter_scope(SCOPE_CTOR, name);
    for (Symbol *p = ctor_params; p; p = p->next)
        if (p->kind == SYM_PARAM)
            insert_symbol(p->name, p->type, p->kind, p->flags);

    enter_scope(SCOPE_CLASS, name);
    for (Symbol *p = ctor_params; p; p = p->next)
        if (p->kind != SYM_PARAM)       /* val / var parameter = property */
            insert_symbol(p->name, p->type, p->kind, p->flags);
}

void leave_class_scopes(void) {
    leave_scope();
    leave_scope();
}

/* ----------------------------------------------------------------------
 *  Built-in names
 * -------------------------------------------------------------------- */
static void add_builtins(void) {
    static const char *classes[] = {
        "Any", "Nothing", "Unit", "Boolean", "Byte", "Short", "Int", "Long",
        "Float", "Double", "Char", "String", "Array", "IntArray", "List",
        "MutableList", "Set", "MutableSet", "Map", "MutableMap", "Pair",
        "Exception", "RuntimeException", "IllegalArgumentException",
        "IllegalStateException", "Throwable", "Comparable", "Iterator", NULL
    };
    static const char *funcs[] = {
        "println", "print", "readLine", "listOf", "mutableListOf", "arrayOf",
        "intArrayOf", "setOf", "mutableSetOf", "mapOf", "mutableMapOf",
        "emptyList", "require", "check", "error", "TODO", "run", "with",
        "let", "apply", "also", "maxOf", "minOf", "to", "repeat", NULL
    };
    for (int i = 0; classes[i]; i++)
        insert_symbol(classes[i], create_base_type(classes[i], NULL), SYM_CLASS, MODF_PUBLIC);
    for (int i = 0; funcs[i]; i++)
        declare_function(funcs[i], NULL, NULL, MODF_PUBLIC);
}

void init_symbol_table(void) {
    cur_scope = NULL;
    builtin_scope = enter_scope(SCOPE_BUILTIN, "builtin");
    add_builtins();
    global_scope = enter_scope(SCOPE_GLOBAL, "file");
}

/* ----------------------------------------------------------------------
 *  Deferred reference checking
 *
 *  Spec ch.6: in DECLARATION scopes (top level, class body) a name may be
 *  used before it is declared; in STATEMENT scopes (blocks) it may not.
 *  A single pass can not know the first case, so a name which is not
 *  found at the point of use is remembered and re-checked at the end.
 * -------------------------------------------------------------------- */
typedef struct Pending {
    char *name;
    Scope *scope;
    int line;
    struct Pending *next;
} Pending;

static Pending *pending_head = NULL, *pending_tail = NULL;

void record_reference(const char *name) {
    Pending *p = xmalloc(sizeof(Pending));
    p->name  = xstrdup(name);
    p->scope = cur_scope;
    p->line  = line_count;
    if (pending_tail) pending_tail->next = p; else pending_head = p;
    pending_tail = p;
}

void resolve_pending_references(void) {
    for (Pending *p = pending_head; p; p = p->next) {
        Symbol *found = NULL;
        for (Scope *sc = p->scope; sc && !found; sc = sc->parent)
            for (Symbol *s = sc->head; s; s = s->next)
                if (strcmp(s->name, p->name) == 0) { found = s; break; }

        if (!found) {
            fprintf(stderr,
                "Semantic Warning (line %d): unresolved reference '%s'.\n",
                p->line, p->name);
            semantic_warnings++;
        } else if (found->scope->kind == SCOPE_BLOCK) {
            fprintf(stderr,
                "Semantic Error (line %d): '%s' is used before its "
                "declaration (declared on line %d).\n",
                p->line, p->name, found->line);
            semantic_errors++;
        }
        /* found in global / class scope: forward reference is legal */
    }
}

/* ----------------------------------------------------------------------
 *  Printing
 * -------------------------------------------------------------------- */
static void modifiers_to_string(int f, char *buf, int size) {
    static const struct { int bit; const char *name; } tbl[] = {
        {MODF_PUBLIC,"public"},{MODF_PRIVATE,"private"},{MODF_PROTECTED,"protected"},
        {MODF_INTERNAL,"internal"},{MODF_ABSTRACT,"abstract"},{MODF_FINAL,"final"},
        {MODF_OPEN,"open"},{MODF_OVERRIDE,"override"},{MODF_CONST,"const"},
        {MODF_LATEINIT,"lateinit"},{MODF_ENUM,"enum"},{MODF_SEALED,"sealed"},
        {MODF_DATA,"data"},{MODF_INNER,"inner"},{MODF_INLINE,"inline"},
        {MODF_SUSPEND,"suspend"},{MODF_OPERATOR,"operator"},{MODF_VARARG,"vararg"},
        {MODF_ANNOTATION,"annotation"},{MODF_INFIX,"infix"}
    };
    buf[0] = '\0';
    for (unsigned i = 0; i < sizeof tbl / sizeof tbl[0]; i++)
        if (f & tbl[i].bit) {
            if (buf[0]) append_str(buf, size, " ");
            append_str(buf, size, tbl[i].name);
        }
    if (!buf[0]) append_str(buf, size, "-");
}

static void symbol_type_string(Symbol *s, char *buf, int size) {
    buf[0] = '\0';
    if (s->kind == SYM_FUNCTION) {
        append_str(buf, size, "(");
        for (Symbol *p = s->params; p; p = p->next) {
            append_str(buf, size, p->name);
            append_str(buf, size, ": ");
            type_to_string(p->type, buf, size);
            if (p->next) append_str(buf, size, ", ");
        }
        append_str(buf, size, ") -> ");
        type_to_string(s->type, buf, size);
    } else if (s->kind == SYM_CLASS || s->kind == SYM_INTERFACE || s->kind == SYM_OBJECT) {
        append_str(buf, size, "-");
    } else {
        type_to_string(s->type, buf, size);
    }
}

static void print_scope(Scope *sc, int indent) {
    char pad[64];
    int n = indent * 4; if (n > 60) n = 60;
    memset(pad, ' ', n); pad[n] = '\0';

    if (sc->kind == SCOPE_BUILTIN) {
        int cnt = 0;
        for (Symbol *s = sc->head; s; s = s->next) cnt++;
        printf("%sScope: builtin (%d predefined names, hidden)\n", pad, cnt);
    } else {
        printf("%sScope: %s '%s' (level %d)\n", pad, scope_kind_name(sc->kind), sc->name, sc->level);
        if (!sc->head) printf("%s  (no symbols)\n", pad);
        for (Symbol *s = sc->head; s; s = s->next) {
            char t[512], m[128];
            symbol_type_string(s, t, sizeof t);
            modifiers_to_string(s->flags, m, sizeof m);
            printf("%s  %-10s %-12s type: %-34s mods: %-18s line %d\n",
                   pad, kind_name(s->kind), s->name, t, m, s->line);
        }
    }
    for (Scope *c = sc->first_child; c; c = c->next_sibling)
        print_scope(c, indent + 1);
}

void print_symbol_table(void) {
    printf("\n================ Kotlin Symbol Table ================\n");
    if (builtin_scope) print_scope(builtin_scope, 0);
    printf("=====================================================\n");
}
