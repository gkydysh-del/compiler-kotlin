#include "ast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ASTNode *ast_root = NULL;

static char *ast_strdup(const char *s) {
    if (!s) return NULL;
    size_t len = strlen(s) + 1;
    char *copy = (char *)malloc(len);
    if (copy) {
        memcpy(copy, s, len);
    }
    return copy;
}

ASTNode *ast_new_node(ASTNodeType type, int line) {
    ASTNode *node = (ASTNode *)calloc(1, sizeof(ASTNode));
    if (!node) {
        fprintf(stderr, "Fatal: out of memory while creating AST node\n");
        exit(1);
    }
    node->type = type;
    node->line = line;
    node->is_mutable = -1;
    return node;
}

ASTNode *ast_new_ident(const char *name, int line) {
    ASTNode *node = ast_new_node(NODE_IDENT_EXPR, line);
    node->name = ast_strdup(name);
    return node;
}

ASTNode *ast_new_int(long long val, int line) {
    ASTNode *node = ast_new_node(NODE_INT_LITERAL, line);
    node->int_val = val;
    return node;
}

ASTNode *ast_new_float(double val, int line) {
    ASTNode *node = ast_new_node(NODE_FLOAT_LITERAL, line);
    node->float_val = val;
    return node;
}

ASTNode *ast_new_string(const char *val, int line) {
    ASTNode *node = ast_new_node(NODE_STRING_LITERAL, line);
    node->str_val = ast_strdup(val);
    return node;
}

ASTNode *ast_new_bool(int val, int line) {
    ASTNode *node = ast_new_node(NODE_BOOL_LITERAL, line);
    node->int_val = val ? 1 : 0;
    return node;
}

ASTNode *ast_new_null(int line) {
    return ast_new_node(NODE_NULL_LITERAL, line);
}

ASTNode *ast_new_unary(const char *op, ASTNode *operand, int line) {
    ASTNode *node = ast_new_node(NODE_UNARY_EXPR, line);
    node->name = ast_strdup(op);
    ast_add_child(node, operand);
    return node;
}

ASTNode *ast_new_binary(const char *op, ASTNode *left, ASTNode *right, int line) {
    ASTNode *node = ast_new_node(NODE_BINARY_EXPR, line);
    node->name = ast_strdup(op);
    ast_add_child(node, left);
    ast_add_child(node, right);
    return node;
}

void ast_add_child(ASTNode *parent, ASTNode *child) {
    if (!parent || !child) return;

    if (parent->child_count >= parent->child_capacity) {
        size_t new_cap = (parent->child_capacity == 0) ? 4 : parent->child_capacity * 2;
        ASTNode **new_arr = (ASTNode **)realloc(parent->children, new_cap * sizeof(ASTNode *));
        if (!new_arr) {
            fprintf(stderr, "Fatal: out of memory while resizing AST children\n");
            exit(1);
        }
        parent->children = new_arr;
        parent->child_capacity = new_cap;
    }

    parent->children[parent->child_count++] = child;
}

static const char *node_type_to_str(ASTNodeType type) {
    switch (type) {
        case NODE_PROGRAM:        return "Program";
        case NODE_BLOCK:          return "Block";
        case NODE_DECL_LIST:      return "DeclList";
        case NODE_STMT_LIST:      return "StmtList";
        case NODE_ARG_LIST:       return "ArgList";
        case NODE_PARAM_LIST:     return "ParamList";
        case NODE_FUN_DECL:       return "FunDecl";
        case NODE_VAR_DECL:       return "VarDecl";
        case NODE_CLASS_DECL:     return "ClassDecl";
        case NODE_INTERFACE_DECL: return "InterfaceDecl";
        case NODE_OBJECT_DECL:    return "ObjectDecl";
        case NODE_PARAM:          return "Param";
        case NODE_EXPR_STMT:      return "ExprStmt";
        case NODE_RETURN_STMT:    return "ReturnStmt";
        case NODE_IF_STMT:        return "IfStmt";
        case NODE_FOR_STMT:       return "ForStmt";
        case NODE_WHILE_STMT:     return "WhileStmt";
        case NODE_TRY_STMT:       return "TryStmt";
        case NODE_CATCH_CLAUSE:   return "CatchClause";
        case NODE_ASSIGN_STMT:    return "AssignStmt";
        case NODE_BINARY_EXPR:    return "BinaryExpr";
        case NODE_UNARY_EXPR:     return "UnaryExpr";
        case NODE_CALL_EXPR:      return "CallExpr";
        case NODE_MEMBER_EXPR:    return "MemberExpr";
        case NODE_INDEX_EXPR:     return "IndexExpr";
        case NODE_IDENT_EXPR:     return "Ident";
        case NODE_INT_LITERAL:    return "IntLiteral";
        case NODE_FLOAT_LITERAL:  return "FloatLiteral";
        case NODE_STRING_LITERAL: return "StringLiteral";
        case NODE_BOOL_LITERAL:   return "BoolLiteral";
        case NODE_NULL_LITERAL:   return "NullLiteral";
        default:                  return "UnknownNode";
    }
}

void ast_print(const ASTNode *node, int indent) {
    if (!node) return;

    for (int i = 0; i < indent; i++) {
        printf("  ");
    }

    printf("%s", node_type_to_str(node->type));

    if (node->name) {
        printf(" (name/op: '%s')", node->name);
    }
    if (node->type == NODE_VAR_DECL && node->is_mutable != -1) {
        printf(" [%s]", node->is_mutable ? "var" : "val");
    }
    if (node->type_name) {
        printf(" : %s", node->type_name);
    }
    if (node->type == NODE_INT_LITERAL) {
        printf(" = %lld", node->int_val);
    } else if (node->type == NODE_FLOAT_LITERAL) {
        printf(" = %g", node->float_val);
    } else if (node->type == NODE_STRING_LITERAL && node->str_val) {
        printf(" = \"%s\"", node->str_val);
    } else if (node->type == NODE_BOOL_LITERAL) {
        printf(" = %s", node->int_val ? "true" : "false");
    } else if (node->type == NODE_NULL_LITERAL) {
        printf(" = null");
    }

    if (node->line > 0) {
        printf(" [line %d]", node->line);
    }
    printf("\n");

    for (size_t i = 0; i < node->child_count; i++) {
        ast_print(node->children[i], indent + 1);
    }
}

void ast_free(ASTNode *node) {
    if (!node) return;

    for (size_t i = 0; i < node->child_count; i++) {
        ast_free(node->children[i]);
    }
    free(node->children);
    free(node->name);
    free(node->type_name);
    free(node->str_val);
    free(node);
}