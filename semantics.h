#ifndef SEMANTICS_H
#define SEMANTICS_H

#include "ast.h"
#include "symbol_table.h"

/* ======================================================================
 *  Semantic analysis for Kotlin (type checking).
 *
 *  Division of work:
 *    symbol_table.c : scopes, redeclaration / conflicting overloads,
 *                     forward / unresolved references   (parse time)
 *    semantics.c    : expression types, assignments, calls, nullability,
 *                     return / break / continue rules   (after parsing)
 *
 *  Usage (after yyparse() succeeded, before Generate_IR):
 *      check_semantics(ast_root);
 *      resolve_pending_references();
 *  The AST is NOT modified (node->type stays the node kind), so
 *  ir_generator.c keeps working on the same tree.
 * ====================================================================== */

/* set by the parser on a parameter Symbol that has a default value */
#define SEM_PARAM_DEFAULT (1 << 27)

void check_semantics(ASTNode *root);

int  are_types_compatible(Type *expected, Type *actual);   /* actual <: expected */
int  is_numeric_type(const Type *t);
int  is_boolean_type(const Type *t);

/* kept for compatibility with the old IR code */
int  get_type_size(const Type *t);
int  get_member_offset(const Type *owner_type, const char *member_name);

#endif /* SEMANTICS_H */