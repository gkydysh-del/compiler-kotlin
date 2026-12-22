%locations

%code requires {
    #include "ast.h"
    #include "symbol_table.h"
}

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "semantics.h"
#include "ir_generator.h"

extern int yylex();
extern int line_count;
extern char* yytext;
extern FILE* yyin;

/* defined in the lexer (list of unique identifiers seen) */
void print_identifier_table(void);

void yyerror(const char *s);

/* full type text ("String?", "List<Int>") for the AST; nullable / generic
   types have no ->name, so ->name alone would lose them */
static char *type_str(Type *t) {
    if (!t) return NULL;
    char buf[256];
    buf[0] = '\0';
    type_to_string(t, buf, sizeof buf);
    return strdup(buf);
}

/* parameters of a function as AST (NODE_PARAM_LIST -> NODE_PARAM);
   int_val = 1 when the parameter has a default value */
static ASTNode *params_to_ast(Symbol *ps, int line) {
    ASTNode *list = ast_new_node(NODE_PARAM_LIST, line);
    for (Symbol *p = ps; p; p = p->next) {
        ASTNode *n = ast_new_node(NODE_PARAM, p->line);
        n->name = strdup(p->name);
        n->type_name = type_str(p->type);
        n->int_val = (p->flags & SEM_PARAM_DEFAULT) ? 1 : 0;
        ast_add_child(list, n);
    }
    return list;
}
%}

%union {
    char     *str;
    int       ival;      /* modifier bitmask / val-var flag / funBody flag */
    Type     *type;
    TypeList *tlist;
    Symbol   *sym;
    ASTNode  *ast;
}

/* ================= TOKEN DEFINITIONS ================= */
%printer { fprintf(yyo, "%s", $$ ? $$ : ""); } <str>
%token <str> IDENTIFIER INT_CONST FLOAT_CONST CHAR_CONST STRING_LITERAL BOOL_CONST

/* Kotlin Keywords */
%token KEYWORD_IMPORT KEYWORD_CLASS KEYWORD_INTERFACE KEYWORD_OBJECT KEYWORD_FUN
%token KEYWORD_VAL KEYWORD_VAR KEYWORD_IF KEYWORD_ELSE KEYWORD_WHEN
%token KEYWORD_FOR KEYWORD_WHILE KEYWORD_DO KEYWORD_RETURN KEYWORD_BREAK KEYWORD_CONTINUE
%token KEYWORD_TRY KEYWORD_CATCH KEYWORD_FINALLY KEYWORD_THROW KEYWORD_THIS
%token KEYWORD_PACKAGE KEYWORD_IS KEYWORD_NOT_IS KEYWORD_AS OP_AS_SAFE
%token NULL_CONST KEYWORD_IN

/* Modifiers */
%token MOD_PUBLIC MOD_PRIVATE MOD_PROTECTED MOD_INTERNAL
%token MOD_ABSTRACT MOD_FINAL MOD_OPEN MOD_OVERRIDE
%token MOD_CONST MOD_LATEINIT MOD_ENUM MOD_SEALED MOD_DATA
%token MOD_INNER MOD_INLINE MOD_SUSPEND MOD_OPERATOR
%token MOD_VARARG MOD_ANNOTATION MOD_INFIX

/* Operators & Special Symbols */
%token OP_EQ OP_NOT_EQ OP_LE OP_GE OP_AND OP_OR
%token OP_ARROW OP_SAFE_NAV OP_ELVIS OP_RANGE
%token OP_ADD_ASSIGN OP_SUB_ASSIGN OP_MUL_ASSIGN OP_DIV_ASSIGN OP_MOD_ASSIGN
%token OP_INCR OP_DECR

/* Non-terminal types */
%type <ival>  modifiers modifier valVarOpt
%type <type>  type simpleType retTypeOpt typeAnnOpt
%type <tlist> typeArgsOpt typeListOpt typeList
%type <sym>   param paramList paramListOpt classParam classParamList
%type <sym>   classParamListOpt primaryCtorOpt

%type <ast>   funBody initOpt defaultOpt
%type <ast>   kotlinFile topLevelList declaration
%type <ast>   classDecl objectDecl funDecl propertyDecl
%type <ast>   classBodyOpt memberList
%type <ast>   block statements statement exprOpt iterationStatement controlBody
%type <ast>   expr assignmentExpr logicalOrExpr logicalAndExpr equalityExpr
%type <ast>   relationalExpr namedCheckExpr elvisExpr rangeExpr
%type <ast>   additiveExpr multiplicativeExpr asExpr unaryExpr postfixExpr primary
%type <ast>   argListOpt argList
%type <ast>   ifExpr whenExpr whenSubjectOpt whenEntries whenEntry whenCondList whenCond
%type <ast>   tryExpr finallyBlock catchList catchClause

/* ================= PRECEDENCE & ASSOCIATIVITY ================= */
%right '=' OP_ADD_ASSIGN OP_SUB_ASSIGN OP_MUL_ASSIGN OP_DIV_ASSIGN OP_MOD_ASSIGN
%left OP_OR
%left OP_AND
%left OP_EQ OP_NOT_EQ
%left '<' '>' OP_LE OP_GE
%left KEYWORD_IN KEYWORD_IS KEYWORD_NOT_IS
%left OP_ELVIS
%left OP_RANGE
%left '+' '-'
%left '*' '/' '%'
%left KEYWORD_AS OP_AS_SAFE
%right UMINUS PREFIX POSTFIX
%nonassoc LOWER_THAN_ELSE
%nonassoc KEYWORD_ELSE

%%

/* ================= 1) FILE / IMPORTS ================= */
kotlinFile
    : packageHeaderOpt importList topLevelList
        {
            $$ = ast_new_node(NODE_PROGRAM, @1.first_line ? @1.first_line : 1);
            if ($3) ast_add_child($$, $3);
            ast_root = $$;
        }
    ;

packageHeaderOpt
    : /* empty */
    | KEYWORD_PACKAGE qualifiedName semiOpt
    ;

importList
    : /* empty */
    | importList KEYWORD_IMPORT qualifiedName semiOpt
    ;

qualifiedName
    : IDENTIFIER
    | qualifiedName '.' IDENTIFIER
    ;

semiOpt
    : /* empty */
    | ';'
    ;

topLevelList
    : /* empty */
        { $$ = ast_new_node(NODE_DECL_LIST, 0); }
    | topLevelList declaration semiOpt
        {
            $$ = $1;
            if ($2) ast_add_child($$, $2);
        }
    ;

declaration
    : classDecl     { $$ = $1; }
    | objectDecl    { $$ = $1; }
    | funDecl       { $$ = $1; }
    | propertyDecl  { $$ = $1; }
    ;

/* ================= 2) MODIFIERS ================= */
modifiers
    : /* empty */          { $$ = 0; }
    | modifiers modifier   { $$ = $1 | $2; }
    ;

modifier
    : MOD_PUBLIC     { $$ = MODF_PUBLIC; }
    | MOD_PRIVATE    { $$ = MODF_PRIVATE; }
    | MOD_PROTECTED  { $$ = MODF_PROTECTED; }
    | MOD_INTERNAL   { $$ = MODF_INTERNAL; }
    | MOD_ABSTRACT   { $$ = MODF_ABSTRACT; }
    | MOD_FINAL      { $$ = MODF_FINAL; }
    | MOD_OPEN       { $$ = MODF_OPEN; }
    | MOD_OVERRIDE   { $$ = MODF_OVERRIDE; }
    | MOD_CONST      { $$ = MODF_CONST; }
    | MOD_LATEINIT   { $$ = MODF_LATEINIT; }
    | MOD_ENUM       { $$ = MODF_ENUM; }
    | MOD_SEALED     { $$ = MODF_SEALED; }
    | MOD_DATA       { $$ = MODF_DATA; }
    | MOD_INNER      { $$ = MODF_INNER; }
    | MOD_INLINE     { $$ = MODF_INLINE; }
    | MOD_SUSPEND    { $$ = MODF_SUSPEND; }
    | MOD_OPERATOR   { $$ = MODF_OPERATOR; }
    | MOD_VARARG     { $$ = MODF_VARARG; }
    | MOD_ANNOTATION { $$ = MODF_ANNOTATION; }
    | MOD_INFIX      { $$ = MODF_INFIX; }
    ;

/* ================= 3) CLASS / INTERFACE / OBJECT ================= */
classDecl
    : modifiers KEYWORD_CLASS IDENTIFIER primaryCtorOpt
        {
            set_decl_line(@3.first_line);
            insert_symbol($3, create_base_type($3, NULL), SYM_CLASS, $1);
            enter_class_scopes($3, $4);
        }
      superTypesOpt classBodyOpt
        {
            leave_class_scopes();
            $$ = ast_new_node(NODE_CLASS_DECL, @3.first_line);
            $$->name = strdup($3);
            if ($7) ast_add_child($$, $7);
        }
    | modifiers KEYWORD_INTERFACE IDENTIFIER
        {
            set_decl_line(@3.first_line);
            insert_symbol($3, create_base_type($3, NULL), SYM_INTERFACE, $1);
            enter_scope(SCOPE_CLASS, $3);
        }
      superTypesOpt classBodyOpt
        {
            leave_scope();
            $$ = ast_new_node(NODE_INTERFACE_DECL, @3.first_line);
            $$->name = strdup($3);
            if ($6) ast_add_child($$, $6);
        }
    ;

objectDecl
    : modifiers KEYWORD_OBJECT IDENTIFIER
        {
            set_decl_line(@3.first_line);
            insert_symbol($3, create_base_type($3, NULL), SYM_OBJECT, $1);
            enter_scope(SCOPE_CLASS, $3);
        }
      superTypesOpt classBodyOpt
        {
            leave_scope();
            $$ = ast_new_node(NODE_OBJECT_DECL, @3.first_line);
            $$->name = strdup($3);
            if ($6) ast_add_child($$, $6);
        }
    ;

primaryCtorOpt
    : /* empty */                   { $$ = NULL; }
    | '(' classParamListOpt ')'     { $$ = $2; }
    ;

classParamListOpt
    : /* empty */                   { $$ = NULL; }
    | classParamList                { $$ = $1; }
    ;

classParamList
    : classParam                    { $$ = $1; }
    | classParamList ',' classParam { $$ = append_symbol($1, $3); }
    ;

classParam
    : modifiers valVarOpt IDENTIFIER ':' type defaultOpt
        {
            SymbolKind k = ($2 == 1) ? SYM_VAL : ($2 == 2) ? SYM_VAR : SYM_PARAM;
            set_decl_line(@3.first_line);
            $$ = create_symbol($3, $5, k, $1);
        }
    ;

valVarOpt
    : /* empty */   { $$ = 0; }
    | KEYWORD_VAL   { $$ = 1; }
    | KEYWORD_VAR   { $$ = 2; }
    ;

defaultOpt
    : /* empty */   { $$ = NULL; }
    | '=' expr      { $$ = $2; }
    ;

superTypesOpt
    : /* empty */
    | ':' superTypeList
    ;

superTypeList
    : superType
    | superTypeList ',' superType
    ;

superType
    : type
    | type '(' argListOpt ')'
    ;

classBodyOpt
    : /* empty */            { $$ = NULL; }
    | '{' memberList '}'   { $$ = $2; }
    ;

memberList
    : /* empty */
        { $$ = ast_new_node(NODE_DECL_LIST, 0); }
    | memberList declaration semiOpt
        {
            $$ = $1;
            if ($2) ast_add_child($$, $2);
        }
    ;

/* ================= 4) FUNCTIONS / PROPERTIES ================= */
funDecl
    : modifiers KEYWORD_FUN IDENTIFIER '(' paramListOpt ')' retTypeOpt
        {
            set_decl_line(@3.first_line);
            $<sym>$ = declare_function($3, $5, $7, $1);
            enter_scope(SCOPE_FUNCTION, $3);
            add_parameters_to_scope($5);
        }
      funBody
        {
            Symbol *f = $<sym>8;
            if (f && !f->type && $9 && $9->type == NODE_BLOCK)
                f->type = create_base_type("Unit", NULL);
            leave_scope();

            $$ = ast_new_node(NODE_FUN_DECL, @3.first_line);
            $$->name = strdup($3);
            $$->type_name = type_str($7);
            ast_add_child($$, params_to_ast($5, @3.first_line));
            if ($9) ast_add_child($$, $9);        /* the body (was dropped before) */
        }
    ;

funBody
    : /* empty */   { $$ = NULL; }
    | block         { $$ = $1; }
    | '=' expr      {
                        /* fun f() = e   ==   fun f() { return e } */
                        $$ = ast_new_node(NODE_RETURN_STMT, @1.first_line);
                        if ($2) ast_add_child($$, $2);
                    }
    ;

retTypeOpt
    : /* empty */   { $$ = NULL; }
    | ':' type      { $$ = $2; }
    ;

paramListOpt
    : /* empty */   { $$ = NULL; }
    | paramList     { $$ = $1; }
    ;

paramList
    : param                 { $$ = $1; }
    | paramList ',' param   { $$ = append_symbol($1, $3); }
    ;

param
    : modifiers IDENTIFIER ':' type defaultOpt
        {
            set_decl_line(@2.first_line);
            $$ = create_symbol($2, $4, SYM_PARAM, $1 | ($5 ? SEM_PARAM_DEFAULT : 0));
        }
    ;

propertyDecl
    : modifiers KEYWORD_VAL IDENTIFIER typeAnnOpt initOpt
        {
            set_decl_line(@3.first_line);
            insert_symbol($3, $4, SYM_VAL, $1);
            $$ = ast_new_node(NODE_VAR_DECL, @3.first_line);
            $$->name = strdup($3);
            $$->is_mutable = 0;
            $$->type_name = type_str($4);
            if ($5) ast_add_child($$, $5);
        }
    | modifiers KEYWORD_VAR IDENTIFIER typeAnnOpt initOpt
        {
            set_decl_line(@3.first_line);
            insert_symbol($3, $4, SYM_VAR, $1);
            $$ = ast_new_node(NODE_VAR_DECL, @3.first_line);
            $$->name = strdup($3);
            $$->is_mutable = 1;
            $$->type_name = type_str($4);
            if ($5) ast_add_child($$, $5);
        }
    ;

typeAnnOpt
    : /* empty */   { $$ = NULL; }
    | ':' type      { $$ = $2; }
    ;

initOpt
    : /* empty */   { $$ = NULL; }
    | '=' expr      { $$ = $2; }
    ;

/* ================= 5) TYPES ================= */
type
    : simpleType                            { $$ = $1; }
    | simpleType '?'                        { $$ = create_nullable_type($1); }
    | '(' typeListOpt ')' OP_ARROW type     { $$ = create_function_type($2, $5); }
    ;

simpleType
    : IDENTIFIER typeArgsOpt                { $$ = create_base_type($1, $2); }
    | simpleType '.' IDENTIFIER typeArgsOpt { $$ = qualify_type($1, $3, $4); }
    ;

typeArgsOpt
    : /* empty */           { $$ = NULL; }
    | '<' typeList '>'      { $$ = $2; }
    ;

typeListOpt
    : /* empty */           { $$ = NULL; }
    | typeList              { $$ = $1; }
    ;

typeList
    : type                  { $$ = typelist_append(NULL, $1); }
    | typeList ',' type     { $$ = typelist_append($1, $3); }
    ;

/* ================= 6) STATEMENTS ================= */
block
    : '{' { enter_scope(SCOPE_BLOCK, "block"); } statements '}'
        {
            leave_scope();
            $$ = ast_new_node(NODE_BLOCK, @1.first_line);
            if ($3) ast_add_child($$, $3);
        }
    ;

statements
    : /* empty */
        { $$ = ast_new_node(NODE_STMT_LIST, 0); }
    | statements statement
        {
            $$ = $1;
            if ($2) ast_add_child($$, $2);
        }
    ;

statement
    : propertyDecl semiOpt
        { $$ = $1; }
    | funDecl semiOpt
        { $$ = $1; }
    | iterationStatement
        { $$ = $1; }
    | KEYWORD_RETURN exprOpt semiOpt
        {
            $$ = ast_new_node(NODE_RETURN_STMT, @1.first_line);
            if ($2) ast_add_child($$, $2);
        }
    | KEYWORD_BREAK semiOpt
        { $$ = ast_new_node(NODE_BREAK_STMT, @1.first_line); }
    | KEYWORD_CONTINUE semiOpt
        { $$ = ast_new_node(NODE_CONTINUE_STMT, @1.first_line); }
    | KEYWORD_THROW expr semiOpt
        {
            $$ = ast_new_node(NODE_THROW_STMT, @1.first_line);
            if ($2) ast_add_child($$, $2);
        }
    | expr semiOpt
        {
            $$ = ast_new_node(NODE_EXPR_STMT, @1.first_line);
            if ($1) ast_add_child($$, $1);
        }
    | ';'
        { $$ = NULL; }
    ;

exprOpt
    : /* empty */ { $$ = NULL; }
    | expr        { $$ = $1; }
    ;

iterationStatement
    : KEYWORD_WHILE '(' expr ')' controlBody
        {
            $$ = ast_new_node(NODE_WHILE_STMT, @1.first_line);
            if ($3) ast_add_child($$, $3);
            if ($5) ast_add_child($$, $5);
        }
    | KEYWORD_DO controlBody KEYWORD_WHILE '(' expr ')' semiOpt
        {
            $$ = ast_new_node(NODE_DO_WHILE_STMT, @1.first_line);
            if ($2) ast_add_child($$, $2);
            if ($5) ast_add_child($$, $5);
        }
    | KEYWORD_FOR '(' IDENTIFIER KEYWORD_IN expr ')'
        {
            enter_scope(SCOPE_BLOCK, "for");
            set_decl_line(@3.first_line);
            insert_symbol($3, NULL, SYM_VAL, 0);
        }
      controlBody
        {
            leave_scope();
            $$ = ast_new_node(NODE_FOR_STMT, @1.first_line);
            $$->name = strdup($3);
            if ($5) ast_add_child($$, $5);
            if ($8) ast_add_child($$, $8);
        }
    ;

controlBody
    : block     { $$ = $1; }
    | statement { $$ = $1; }
    ;

/* ================= 7) EXPRESSIONS ================= */
expr
    : assignmentExpr { $$ = $1; }
    ;

assignmentExpr
    : logicalOrExpr
        { $$ = $1; }
    | postfixExpr '=' assignmentExpr
        {
            $$ = ast_new_node(NODE_ASSIGN_STMT, @2.first_line);
            $$->name = strdup("=");
            ast_add_child($$, $1);
            ast_add_child($$, $3);
        }
    | postfixExpr OP_ADD_ASSIGN assignmentExpr
        {
            $$ = ast_new_node(NODE_ASSIGN_STMT, @2.first_line);
            $$->name = strdup("+=");
            ast_add_child($$, $1);
            ast_add_child($$, $3);
        }
    | postfixExpr OP_SUB_ASSIGN assignmentExpr
        {
            $$ = ast_new_node(NODE_ASSIGN_STMT, @2.first_line);
            $$->name = strdup("-=");
            ast_add_child($$, $1);
            ast_add_child($$, $3);
        }
    | postfixExpr OP_MUL_ASSIGN assignmentExpr
        {
            $$ = ast_new_node(NODE_ASSIGN_STMT, @2.first_line);
            $$->name = strdup("*=");
            ast_add_child($$, $1);
            ast_add_child($$, $3);
        }
    | postfixExpr OP_DIV_ASSIGN assignmentExpr
        {
            $$ = ast_new_node(NODE_ASSIGN_STMT, @2.first_line);
            $$->name = strdup("/=");
            ast_add_child($$, $1);
            ast_add_child($$, $3);
        }
    | postfixExpr OP_MOD_ASSIGN assignmentExpr
        {
            $$ = ast_new_node(NODE_ASSIGN_STMT, @2.first_line);
            $$->name = strdup("%=");
            ast_add_child($$, $1);
            ast_add_child($$, $3);
        }
    ;

logicalOrExpr
    : logicalAndExpr
        { $$ = $1; }
    | logicalOrExpr OP_OR logicalAndExpr
        { $$ = ast_new_binary("||", $1, $3, @2.first_line); }
    ;

logicalAndExpr
    : equalityExpr
        { $$ = $1; }
    | logicalAndExpr OP_AND equalityExpr
        { $$ = ast_new_binary("&&", $1, $3, @2.first_line); }
    ;

equalityExpr
    : relationalExpr
        { $$ = $1; }
    | equalityExpr OP_EQ relationalExpr
        { $$ = ast_new_binary("==", $1, $3, @2.first_line); }
    | equalityExpr OP_NOT_EQ relationalExpr
        { $$ = ast_new_binary("!=", $1, $3, @2.first_line); }
    ;

relationalExpr
    : namedCheckExpr
        { $$ = $1; }
    | relationalExpr '<' namedCheckExpr
        { $$ = ast_new_binary("<", $1, $3, @2.first_line); }
    | relationalExpr '>' namedCheckExpr
        { $$ = ast_new_binary(">", $1, $3, @2.first_line); }
    | relationalExpr OP_LE namedCheckExpr
        { $$ = ast_new_binary("<=", $1, $3, @2.first_line); }
    | relationalExpr OP_GE namedCheckExpr
        { $$ = ast_new_binary(">=", $1, $3, @2.first_line); }
    ;

namedCheckExpr
    : elvisExpr
        { $$ = $1; }
    | namedCheckExpr KEYWORD_IN elvisExpr
        { $$ = ast_new_binary("in", $1, $3, @2.first_line); }
    | namedCheckExpr KEYWORD_IS type
        {
            $$ = ast_new_node(NODE_BINARY_EXPR, @2.first_line);
            $$->name = strdup("is");
            ast_add_child($$, $1);
            { char *ts_ = type_str($3); if (ts_) { ast_add_child($$, ast_new_ident(ts_, @3.first_line)); free(ts_); } }
        }
    | namedCheckExpr KEYWORD_NOT_IS type
        {
            $$ = ast_new_node(NODE_BINARY_EXPR, @2.first_line);
            $$->name = strdup("!is");
            ast_add_child($$, $1);
            { char *ts_ = type_str($3); if (ts_) { ast_add_child($$, ast_new_ident(ts_, @3.first_line)); free(ts_); } }
        }
    ;

elvisExpr
    : rangeExpr
        { $$ = $1; }
    | elvisExpr OP_ELVIS rangeExpr
        { $$ = ast_new_binary("?:", $1, $3, @2.first_line); }
    ;

rangeExpr
    : additiveExpr
        { $$ = $1; }
    | rangeExpr OP_RANGE additiveExpr
        { $$ = ast_new_binary("..", $1, $3, @2.first_line); }
    ;

additiveExpr
    : multiplicativeExpr
        { $$ = $1; }
    | additiveExpr '+' multiplicativeExpr
        { $$ = ast_new_binary("+", $1, $3, @2.first_line); }
    | additiveExpr '-' multiplicativeExpr
        { $$ = ast_new_binary("-", $1, $3, @2.first_line); }
    ;

multiplicativeExpr
    : asExpr
        { $$ = $1; }
    | multiplicativeExpr '*' asExpr
        { $$ = ast_new_binary("*", $1, $3, @2.first_line); }
    | multiplicativeExpr '/' asExpr
        { $$ = ast_new_binary("/", $1, $3, @2.first_line); }
    | multiplicativeExpr '%' asExpr
        { $$ = ast_new_binary("%", $1, $3, @2.first_line); }
    ;

asExpr
    : unaryExpr
        { $$ = $1; }
    | asExpr KEYWORD_AS type
        {
            $$ = ast_new_node(NODE_BINARY_EXPR, @2.first_line);
            $$->name = strdup("as");
            ast_add_child($$, $1);
            { char *ts_ = type_str($3); if (ts_) { ast_add_child($$, ast_new_ident(ts_, @3.first_line)); free(ts_); } }
        }
    | asExpr OP_AS_SAFE type
        {
            $$ = ast_new_node(NODE_BINARY_EXPR, @2.first_line);
            $$->name = strdup("as?");
            ast_add_child($$, $1);
            { char *ts_ = type_str($3); if (ts_) { ast_add_child($$, ast_new_ident(ts_, @3.first_line)); free(ts_); } }
        }
    ;

unaryExpr
    : postfixExpr
        { $$ = $1; }
    | '-' unaryExpr %prec UMINUS
        { $$ = ast_new_unary("-", $2, @1.first_line); }
    | '+' unaryExpr %prec UMINUS
        { $$ = ast_new_unary("+", $2, @1.first_line); }
    | '!' unaryExpr
        { $$ = ast_new_unary("!", $2, @1.first_line); }
    | OP_INCR unaryExpr %prec PREFIX
        { $$ = ast_new_unary("++(pre)", $2, @1.first_line); }
    | OP_DECR unaryExpr %prec PREFIX
        { $$ = ast_new_unary("--(pre)", $2, @1.first_line); }
    ;

postfixExpr
    : primary
        { $$ = $1; }
    | postfixExpr '.' IDENTIFIER
        {
            $$ = ast_new_node(NODE_MEMBER_EXPR, @2.first_line);
            $$->name = strdup($3);
            ast_add_child($$, $1);
        }
    | postfixExpr OP_SAFE_NAV IDENTIFIER
        {
            $$ = ast_new_node(NODE_MEMBER_EXPR, @2.first_line);
            $$->name = strdup($3);
            $$->type_name = strdup("?.");
            ast_add_child($$, $1);
        }
    | postfixExpr '(' argListOpt ')'
        {
            $$ = ast_new_node(NODE_CALL_EXPR, @2.first_line);
            ast_add_child($$, $1);
            if ($3) ast_add_child($$, $3);
        }
    | postfixExpr '[' expr ']'
        {
            $$ = ast_new_node(NODE_INDEX_EXPR, @2.first_line);
            ast_add_child($$, $1);
            if ($3) ast_add_child($$, $3);
        }
    | postfixExpr OP_INCR %prec POSTFIX
        { $$ = ast_new_unary("++(post)", $1, @2.first_line); }
    | postfixExpr OP_DECR %prec POSTFIX
        { $$ = ast_new_unary("--(post)", $1, @2.first_line); }
    ;

primary
    : IDENTIFIER
        {
            if (!lookup_symbol($1)) record_reference($1);
            $$ = ast_new_ident($1, @1.first_line);
        }
    | INT_CONST
        {
            $$ = ast_new_int(strtoll($1, NULL, 10), @1.first_line);
            if (strpbrk($1, "lL")) $$->type_name = strdup("Long");
        }
    | FLOAT_CONST
        {
            $$ = ast_new_float(strtod($1, NULL), @1.first_line);
            size_t fl_ = strlen($1);
            if (fl_ && ($1[fl_ - 1] == 'f' || $1[fl_ - 1] == 'F')) $$->type_name = strdup("Float");
        }
    | CHAR_CONST
        {
            $$ = ast_new_string($1, @1.first_line);
            $$->type_name = strdup("Char");          /* a string node marked as Char */
        }
    | STRING_LITERAL
        { $$ = ast_new_string($1, @1.first_line); }
    | BOOL_CONST
        { $$ = ast_new_bool($1 && ($1[0] == 't' || $1[0] == 'T' || $1[0] == '1'), @1.first_line); }
    | NULL_CONST
        { $$ = ast_new_null(@1.first_line); }
    | KEYWORD_THIS
        { $$ = ast_new_ident("this", @1.first_line); }
    | '(' expr ')'
        { $$ = $2; }
    | whenExpr
        { $$ = $1; }
    | tryExpr
        { $$ = $1; }
    | ifExpr
        { $$ = $1; }
    ;

argListOpt
    : /* empty */ { $$ = NULL; }
    | argList     { $$ = $1; }
    ;

argList
    : expr
        {
            $$ = ast_new_node(NODE_ARG_LIST, 0);
            if ($1) ast_add_child($$, $1);
        }
    | argList ',' expr
        {
            $$ = $1;
            if ($3) ast_add_child($$, $3);
        }
    ;

/* ---------- if ---------- */
ifExpr
    : KEYWORD_IF '(' expr ')' controlBody %prec LOWER_THAN_ELSE
        {
            $$ = ast_new_node(NODE_IF_STMT, @1.first_line);
            $$->name = strdup("if");
            if ($3) ast_add_child($$, $3);
            if ($5) ast_add_child($$, $5);
        }
    | KEYWORD_IF '(' expr ')' controlBody KEYWORD_ELSE controlBody
        {
            $$ = ast_new_node(NODE_IF_STMT, @1.first_line);
            $$->name = strdup("if");
            if ($3) ast_add_child($$, $3);
            if ($5) ast_add_child($$, $5);
            if ($7) ast_add_child($$, $7);
        }
    ;

/* ---------- when ---------- */
whenExpr
    : KEYWORD_WHEN whenSubjectOpt '{' whenEntries '}'
        {
            $$ = ast_new_node(NODE_IF_STMT, @1.first_line);
            $$->name = strdup("when");
            if ($2) ast_add_child($$, $2);
            if ($4) ast_add_child($$, $4);
        }
    ;

whenSubjectOpt
    : /* empty */ { $$ = NULL; }
    | '(' expr ')' { $$ = $2; }
    ;

whenEntries
    : /* empty */
        { $$ = ast_new_node(NODE_STMT_LIST, 0); }
    | whenEntries whenEntry
        {
            $$ = $1;
            if ($2) ast_add_child($$, $2);
        }
    ;

whenEntry
    : whenCondList OP_ARROW controlBody semiOpt
        {
            $$ = ast_new_node(NODE_BLOCK, @2.first_line);
            if ($1) ast_add_child($$, $1);
            if ($3) ast_add_child($$, $3);
        }
    | KEYWORD_ELSE OP_ARROW controlBody semiOpt
        {
            $$ = ast_new_node(NODE_BLOCK, @1.first_line);
            $$->name = strdup("else");
            if ($3) ast_add_child($$, $3);
        }
    ;

whenCondList
    : whenCond
        {
            $$ = ast_new_node(NODE_ARG_LIST, 0);
            if ($1) ast_add_child($$, $1);
        }
    | whenCondList ',' whenCond
        {
            $$ = $1;
            if ($3) ast_add_child($$, $3);
        }
    ;

whenCond
    : expr { $$ = $1; }
    ;

/* ---------- try / catch / finally ---------- */
tryExpr
    : KEYWORD_TRY block catchList
        {
            $$ = ast_new_node(NODE_TRY_STMT, @1.first_line);
            if ($2) ast_add_child($$, $2);
            if ($3) ast_add_child($$, $3);
        }
    | KEYWORD_TRY block finallyBlock
        {
            $$ = ast_new_node(NODE_TRY_STMT, @1.first_line);
            if ($2) ast_add_child($$, $2);
            if ($3) ast_add_child($$, $3);
        }
    | KEYWORD_TRY block catchList finallyBlock
        {
            $$ = ast_new_node(NODE_TRY_STMT, @1.first_line);
            if ($2) ast_add_child($$, $2);
            if ($3) ast_add_child($$, $3);
            if ($4) ast_add_child($$, $4);
        }
    ;

finallyBlock
    : KEYWORD_FINALLY block
        {
            $$ = ast_new_node(NODE_BLOCK, @1.first_line);
            $$->name = strdup("finally");
            if ($2) ast_add_child($$, $2);
        }
    ;

catchList
    : catchClause
        {
            $$ = ast_new_node(NODE_STMT_LIST, 0);
            if ($1) ast_add_child($$, $1);
        }
    | catchList catchClause
        {
            $$ = $1;
            if ($2) ast_add_child($$, $2);
        }
    ;

catchClause
    : KEYWORD_CATCH '(' IDENTIFIER ':' type ')'
        {
            enter_scope(SCOPE_BLOCK, "catch");
            set_decl_line(@3.first_line);
            insert_symbol($3, $5, SYM_PARAM, 0);
        }
      block
        {
            leave_scope();
            $$ = ast_new_node(NODE_CATCH_CLAUSE, @3.first_line);
            $$->name = strdup($3);
            $$->type_name = type_str($5);
            if ($8) ast_add_child($$, $8);
        }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Parse error on line %d near '%s': %s\n", line_count, yytext, s);
}
