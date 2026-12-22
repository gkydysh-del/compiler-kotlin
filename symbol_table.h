#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

/* ======================================================================
 *  Symbol table for Kotlin (based on Kotlin spec 1.9: ch.2 types,
 *  ch.4 declarations, ch.6 scopes, ch.11.8 conflicting overloads)
 * ====================================================================== */

typedef struct Type      Type;
typedef struct TypeList  TypeList;
typedef struct Symbol    Symbol;
typedef struct Scope     Scope;

/* ---------------------------- Types -------------------------------- */
typedef enum {
    TYPE_BASE,       /* Int, String, List<Int>, a.b.C ...      */
    TYPE_NULLABLE,   /* T?                                     */
    TYPE_FUNCTION    /* (A, B) -> R                            */
} TypeKind;

struct TypeList {            /* simple linked list of types   */
    Type     *type;
    TypeList *next;
};

struct Type {
    TypeKind  kind;
    char     *name;          /* TYPE_BASE: classifier name           */
    TypeList *type_args;     /* TYPE_BASE: generic arguments (or NULL)*/
    Type     *inner;         /* TYPE_NULLABLE: the T in T?           */
    TypeList *fn_params;     /* TYPE_FUNCTION: parameter types       */
    Type     *fn_return;     /* TYPE_FUNCTION: return type           */
};

/* ---------------------------- Modifiers ---------------------------- */
#define MODF_PUBLIC      (1 << 0)
#define MODF_PRIVATE     (1 << 1)
#define MODF_PROTECTED   (1 << 2)
#define MODF_INTERNAL    (1 << 3)
#define MODF_ABSTRACT    (1 << 4)
#define MODF_FINAL       (1 << 5)
#define MODF_OPEN        (1 << 6)
#define MODF_OVERRIDE    (1 << 7)
#define MODF_CONST       (1 << 8)
#define MODF_LATEINIT    (1 << 9)
#define MODF_ENUM        (1 << 10)
#define MODF_SEALED      (1 << 11)
#define MODF_DATA        (1 << 12)
#define MODF_INNER       (1 << 13)
#define MODF_INLINE      (1 << 14)
#define MODF_SUSPEND     (1 << 15)
#define MODF_OPERATOR    (1 << 16)
#define MODF_VARARG      (1 << 17)
#define MODF_ANNOTATION  (1 << 18)
#define MODF_INFIX       (1 << 19)

/* ---------------------------- Symbols ------------------------------ */
typedef enum {
    SYM_VAL,         /* read-only property / local val   */
    SYM_VAR,         /* mutable property / local var     */
    SYM_PARAM,       /* function / constructor parameter */
    SYM_FUNCTION,
    SYM_CLASS,
    SYM_INTERFACE,
    SYM_OBJECT
} SymbolKind;

struct Symbol {
    SymbolKind kind;
    char      *name;
    Type      *type;      /* declared type; NULL = inferred / unknown   */
    int        flags;     /* MODF_* bitmask                              */
    int        line;      /* line where it was declared                  */
    Symbol    *params;    /* SYM_FUNCTION: list of parameter symbols     */
    Scope     *scope;     /* the scope this symbol lives in              */
    Symbol    *next;      /* next symbol in the same scope               */
};

/* ----------------------------- Scopes ------------------------------ */
/* Spec ch.6: declaration scopes (order does not matter) vs statement
 * scopes (names are bound in order of appearance).                     */
typedef enum {
    SCOPE_BUILTIN,   /* predefined names (println, Int, ...)  - declaration */
    SCOPE_GLOBAL,    /* top level of the file                 - declaration */
    SCOPE_CTOR,      /* primary constructor parameters        - declaration */
    SCOPE_CLASS,     /* class / interface / object body       - declaration */
    SCOPE_FUNCTION,  /* function parameter scope              - declaration */
    SCOPE_BLOCK      /* { ... }, for, catch ...               - statement   */
} ScopeKind;

struct Scope {
    ScopeKind kind;
    char     *name;
    int       level;
    Symbol   *head, *tail;               /* symbols in insertion order */
    Scope    *parent;
    Scope    *first_child, *last_child;
    Scope    *next_sibling;
};


/* ------------------------ Diagnostics counters --------------------- */
extern int semantic_errors;
extern int semantic_warnings;

/* ------------------------- Main interface -------------------------- */
void    init_symbol_table(void);

void set_decl_line(int line);
Symbol *create_symbol(const char *name, Type *type, SymbolKind kind, int flags);
Symbol *append_symbol(Symbol *list, Symbol *s);

/* Insert into the CURRENT scope. Returns NULL (and reports an error) on
 * redeclaration. */
Symbol *insert_symbol(const char *name, Type *type, SymbolKind kind, int flags);

/* Functions may be overloaded (spec 11.8): only an identical signature
 * in the same scope is a conflict. */
Symbol *declare_function(const char *name, Symbol *params, Type *ret, int flags);

Symbol *lookup_symbol(const char *name);                /* current -> outer */
Symbol *lookup_symbol_current_scope(const char *name);  /* current only     */

Scope  *enter_scope(ScopeKind kind, const char *name);
void    leave_scope(void);
Scope  *current_scope(void);

void    add_parameters_to_scope(Symbol *params);

/* class = ctor-parameter scope (outer) + class-body scope (inner)
 * plain ctor params go to the outer one, val/var params become members */
void    enter_class_scopes(const char *name, Symbol *ctor_params);
void    leave_class_scopes(void);

/* Names used before they were found are re-checked at the end of the file */
void    record_reference(const char *name);
void    resolve_pending_references(void);

/* -------------------------- Type helpers --------------------------- */
Type     *create_base_type(const char *name, TypeList *type_args);
Type     *create_nullable_type(Type *inner);
Type     *create_function_type(TypeList *params, Type *ret);
Type     *qualify_type(Type *outer, const char *name, TypeList *args); /* A.B */
TypeList *typelist_append(TypeList *list, Type *t);

void      type_to_string(Type *t, char *buf, int size);

/* ----------------------------- Printing ---------------------------- */
void print_type(Type *t);
void print_symbol_table(void);

#endif /* SYMBOL_TABLE_H */
