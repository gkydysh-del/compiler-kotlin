#ifndef AST_H
#define AST_H

#include <stddef.h>

typedef enum {
    /* البرنامج والقوائم */
    NODE_PROGRAM,
    NODE_BLOCK,
    NODE_DECL_LIST,
    NODE_STMT_LIST,
    NODE_ARG_LIST,
    NODE_PARAM_LIST,

    /* التعريفات (Declarations) */
    NODE_FUN_DECL,
    NODE_VAR_DECL,       /* val / var */
    NODE_CLASS_DECL,
    NODE_INTERFACE_DECL,
    NODE_OBJECT_DECL,
    NODE_PARAM,

    /* الجمل (Statements) */
    NODE_EXPR_STMT,
    NODE_RETURN_STMT,
    NODE_IF_STMT,
    NODE_FOR_STMT,
    NODE_WHILE_STMT,
    NODE_DO_WHILE_STMT,  /* children[0] = body, children[1] = condition */
    NODE_BREAK_STMT,
    NODE_CONTINUE_STMT,
    NODE_THROW_STMT,     /* children[0] = exception expr */
    NODE_TRY_STMT,
    NODE_CATCH_CLAUSE,
    NODE_ASSIGN_STMT,

    /* التعبيرات (Expressions) */
    NODE_BINARY_EXPR,    /* +, -, *, /, %, ==, !=, <, >, <=, >=, &&, ||, .. */
    NODE_UNARY_EXPR,     /* -, +, !, ++, -- */
    NODE_CALL_EXPR,      /* foo(a, b) */
    NODE_MEMBER_EXPR,    /* obj.prop أو obj?.prop */
    NODE_INDEX_EXPR,     /* arr[i] */
    NODE_IDENT_EXPR,     /* اسم متغير أو دالة */
    NODE_INT_LITERAL,
    NODE_FLOAT_LITERAL,
    NODE_STRING_LITERAL,
    NODE_BOOL_LITERAL,
    NODE_NULL_LITERAL
} ASTNodeType;

typedef struct ASTNode {
    ASTNodeType type;
    int line;                /* رقم السطر في ملف Kotlin */

    char *name;              /* اسم معرف / دالة / معامل / معامل عملية (+, ==, ...) */
    char *type_name;         /* نوع البيانات إن وُجد (مثل Int, String?, Double) */
    char *str_val;           /* قيمة نصية للـ literals */
    long long int_val;       /* قيمة صحيحة */
    double float_val;        /* قيمة عشرية */
    int is_mutable;          /* 1 لـ var، 0 لـ val */

    struct ASTNode **children;
    size_t child_count;
    size_t child_capacity;
} ASTNode;

/* الجذر العام للشجرة (يُضبط في parser.y) */
extern ASTNode *ast_root;

/* دوال إنشاء العقد وإدارتها */
ASTNode *ast_new_node(ASTNodeType type, int line);
ASTNode *ast_new_ident(const char *name, int line);
ASTNode *ast_new_int(long long val, int line);
ASTNode *ast_new_float(double val, int line);
ASTNode *ast_new_string(const char *val, int line);
ASTNode *ast_new_bool(int val, int line);
ASTNode *ast_new_null(int line);
ASTNode *ast_new_unary(const char *op, ASTNode *operand, int line);
ASTNode *ast_new_binary(const char *op, ASTNode *left, ASTNode *right, int line);

void ast_add_child(ASTNode *parent, ASTNode *child);
void ast_print(const ASTNode *node, int indent);
void ast_free(ASTNode *node);

#endif /* AST_H */