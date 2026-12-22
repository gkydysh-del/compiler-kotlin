/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 8 "parser.y"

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

#line 113 "parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_IDENTIFIER = 3,                 /* IDENTIFIER  */
  YYSYMBOL_INT_CONST = 4,                  /* INT_CONST  */
  YYSYMBOL_FLOAT_CONST = 5,                /* FLOAT_CONST  */
  YYSYMBOL_CHAR_CONST = 6,                 /* CHAR_CONST  */
  YYSYMBOL_STRING_LITERAL = 7,             /* STRING_LITERAL  */
  YYSYMBOL_BOOL_CONST = 8,                 /* BOOL_CONST  */
  YYSYMBOL_KEYWORD_IMPORT = 9,             /* KEYWORD_IMPORT  */
  YYSYMBOL_KEYWORD_CLASS = 10,             /* KEYWORD_CLASS  */
  YYSYMBOL_KEYWORD_INTERFACE = 11,         /* KEYWORD_INTERFACE  */
  YYSYMBOL_KEYWORD_OBJECT = 12,            /* KEYWORD_OBJECT  */
  YYSYMBOL_KEYWORD_FUN = 13,               /* KEYWORD_FUN  */
  YYSYMBOL_KEYWORD_VAL = 14,               /* KEYWORD_VAL  */
  YYSYMBOL_KEYWORD_VAR = 15,               /* KEYWORD_VAR  */
  YYSYMBOL_KEYWORD_IF = 16,                /* KEYWORD_IF  */
  YYSYMBOL_KEYWORD_ELSE = 17,              /* KEYWORD_ELSE  */
  YYSYMBOL_KEYWORD_WHEN = 18,              /* KEYWORD_WHEN  */
  YYSYMBOL_KEYWORD_FOR = 19,               /* KEYWORD_FOR  */
  YYSYMBOL_KEYWORD_WHILE = 20,             /* KEYWORD_WHILE  */
  YYSYMBOL_KEYWORD_DO = 21,                /* KEYWORD_DO  */
  YYSYMBOL_KEYWORD_RETURN = 22,            /* KEYWORD_RETURN  */
  YYSYMBOL_KEYWORD_BREAK = 23,             /* KEYWORD_BREAK  */
  YYSYMBOL_KEYWORD_CONTINUE = 24,          /* KEYWORD_CONTINUE  */
  YYSYMBOL_KEYWORD_TRY = 25,               /* KEYWORD_TRY  */
  YYSYMBOL_KEYWORD_CATCH = 26,             /* KEYWORD_CATCH  */
  YYSYMBOL_KEYWORD_FINALLY = 27,           /* KEYWORD_FINALLY  */
  YYSYMBOL_KEYWORD_THROW = 28,             /* KEYWORD_THROW  */
  YYSYMBOL_KEYWORD_THIS = 29,              /* KEYWORD_THIS  */
  YYSYMBOL_KEYWORD_PACKAGE = 30,           /* KEYWORD_PACKAGE  */
  YYSYMBOL_KEYWORD_IS = 31,                /* KEYWORD_IS  */
  YYSYMBOL_KEYWORD_NOT_IS = 32,            /* KEYWORD_NOT_IS  */
  YYSYMBOL_KEYWORD_AS = 33,                /* KEYWORD_AS  */
  YYSYMBOL_OP_AS_SAFE = 34,                /* OP_AS_SAFE  */
  YYSYMBOL_NULL_CONST = 35,                /* NULL_CONST  */
  YYSYMBOL_KEYWORD_IN = 36,                /* KEYWORD_IN  */
  YYSYMBOL_MOD_PUBLIC = 37,                /* MOD_PUBLIC  */
  YYSYMBOL_MOD_PRIVATE = 38,               /* MOD_PRIVATE  */
  YYSYMBOL_MOD_PROTECTED = 39,             /* MOD_PROTECTED  */
  YYSYMBOL_MOD_INTERNAL = 40,              /* MOD_INTERNAL  */
  YYSYMBOL_MOD_ABSTRACT = 41,              /* MOD_ABSTRACT  */
  YYSYMBOL_MOD_FINAL = 42,                 /* MOD_FINAL  */
  YYSYMBOL_MOD_OPEN = 43,                  /* MOD_OPEN  */
  YYSYMBOL_MOD_OVERRIDE = 44,              /* MOD_OVERRIDE  */
  YYSYMBOL_MOD_CONST = 45,                 /* MOD_CONST  */
  YYSYMBOL_MOD_LATEINIT = 46,              /* MOD_LATEINIT  */
  YYSYMBOL_MOD_ENUM = 47,                  /* MOD_ENUM  */
  YYSYMBOL_MOD_SEALED = 48,                /* MOD_SEALED  */
  YYSYMBOL_MOD_DATA = 49,                  /* MOD_DATA  */
  YYSYMBOL_MOD_INNER = 50,                 /* MOD_INNER  */
  YYSYMBOL_MOD_INLINE = 51,                /* MOD_INLINE  */
  YYSYMBOL_MOD_SUSPEND = 52,               /* MOD_SUSPEND  */
  YYSYMBOL_MOD_OPERATOR = 53,              /* MOD_OPERATOR  */
  YYSYMBOL_MOD_VARARG = 54,                /* MOD_VARARG  */
  YYSYMBOL_MOD_ANNOTATION = 55,            /* MOD_ANNOTATION  */
  YYSYMBOL_MOD_INFIX = 56,                 /* MOD_INFIX  */
  YYSYMBOL_OP_EQ = 57,                     /* OP_EQ  */
  YYSYMBOL_OP_NOT_EQ = 58,                 /* OP_NOT_EQ  */
  YYSYMBOL_OP_LE = 59,                     /* OP_LE  */
  YYSYMBOL_OP_GE = 60,                     /* OP_GE  */
  YYSYMBOL_OP_AND = 61,                    /* OP_AND  */
  YYSYMBOL_OP_OR = 62,                     /* OP_OR  */
  YYSYMBOL_OP_ARROW = 63,                  /* OP_ARROW  */
  YYSYMBOL_OP_SAFE_NAV = 64,               /* OP_SAFE_NAV  */
  YYSYMBOL_OP_ELVIS = 65,                  /* OP_ELVIS  */
  YYSYMBOL_OP_RANGE = 66,                  /* OP_RANGE  */
  YYSYMBOL_OP_ADD_ASSIGN = 67,             /* OP_ADD_ASSIGN  */
  YYSYMBOL_OP_SUB_ASSIGN = 68,             /* OP_SUB_ASSIGN  */
  YYSYMBOL_OP_MUL_ASSIGN = 69,             /* OP_MUL_ASSIGN  */
  YYSYMBOL_OP_DIV_ASSIGN = 70,             /* OP_DIV_ASSIGN  */
  YYSYMBOL_OP_MOD_ASSIGN = 71,             /* OP_MOD_ASSIGN  */
  YYSYMBOL_OP_INCR = 72,                   /* OP_INCR  */
  YYSYMBOL_OP_DECR = 73,                   /* OP_DECR  */
  YYSYMBOL_74_ = 74,                       /* '='  */
  YYSYMBOL_75_ = 75,                       /* '<'  */
  YYSYMBOL_76_ = 76,                       /* '>'  */
  YYSYMBOL_77_ = 77,                       /* '+'  */
  YYSYMBOL_78_ = 78,                       /* '-'  */
  YYSYMBOL_79_ = 79,                       /* '*'  */
  YYSYMBOL_80_ = 80,                       /* '/'  */
  YYSYMBOL_81_ = 81,                       /* '%'  */
  YYSYMBOL_UMINUS = 82,                    /* UMINUS  */
  YYSYMBOL_PREFIX = 83,                    /* PREFIX  */
  YYSYMBOL_POSTFIX = 84,                   /* POSTFIX  */
  YYSYMBOL_LOWER_THAN_ELSE = 85,           /* LOWER_THAN_ELSE  */
  YYSYMBOL_86_ = 86,                       /* '.'  */
  YYSYMBOL_87_ = 87,                       /* ';'  */
  YYSYMBOL_88_ = 88,                       /* '('  */
  YYSYMBOL_89_ = 89,                       /* ')'  */
  YYSYMBOL_90_ = 90,                       /* ','  */
  YYSYMBOL_91_ = 91,                       /* ':'  */
  YYSYMBOL_92_ = 92,                       /* '{'  */
  YYSYMBOL_93_ = 93,                       /* '}'  */
  YYSYMBOL_94_ = 94,                       /* '?'  */
  YYSYMBOL_95_ = 95,                       /* '!'  */
  YYSYMBOL_96_ = 96,                       /* '['  */
  YYSYMBOL_97_ = 97,                       /* ']'  */
  YYSYMBOL_YYACCEPT = 98,                  /* $accept  */
  YYSYMBOL_kotlinFile = 99,                /* kotlinFile  */
  YYSYMBOL_packageHeaderOpt = 100,         /* packageHeaderOpt  */
  YYSYMBOL_importList = 101,               /* importList  */
  YYSYMBOL_qualifiedName = 102,            /* qualifiedName  */
  YYSYMBOL_semiOpt = 103,                  /* semiOpt  */
  YYSYMBOL_topLevelList = 104,             /* topLevelList  */
  YYSYMBOL_declaration = 105,              /* declaration  */
  YYSYMBOL_modifiers = 106,                /* modifiers  */
  YYSYMBOL_modifier = 107,                 /* modifier  */
  YYSYMBOL_classDecl = 108,                /* classDecl  */
  YYSYMBOL_109_1 = 109,                    /* $@1  */
  YYSYMBOL_110_2 = 110,                    /* $@2  */
  YYSYMBOL_objectDecl = 111,               /* objectDecl  */
  YYSYMBOL_112_3 = 112,                    /* $@3  */
  YYSYMBOL_primaryCtorOpt = 113,           /* primaryCtorOpt  */
  YYSYMBOL_classParamListOpt = 114,        /* classParamListOpt  */
  YYSYMBOL_classParamList = 115,           /* classParamList  */
  YYSYMBOL_classParam = 116,               /* classParam  */
  YYSYMBOL_valVarOpt = 117,                /* valVarOpt  */
  YYSYMBOL_defaultOpt = 118,               /* defaultOpt  */
  YYSYMBOL_superTypesOpt = 119,            /* superTypesOpt  */
  YYSYMBOL_superTypeList = 120,            /* superTypeList  */
  YYSYMBOL_superType = 121,                /* superType  */
  YYSYMBOL_classBodyOpt = 122,             /* classBodyOpt  */
  YYSYMBOL_memberList = 123,               /* memberList  */
  YYSYMBOL_funDecl = 124,                  /* funDecl  */
  YYSYMBOL_125_4 = 125,                    /* @4  */
  YYSYMBOL_funBody = 126,                  /* funBody  */
  YYSYMBOL_retTypeOpt = 127,               /* retTypeOpt  */
  YYSYMBOL_paramListOpt = 128,             /* paramListOpt  */
  YYSYMBOL_paramList = 129,                /* paramList  */
  YYSYMBOL_param = 130,                    /* param  */
  YYSYMBOL_propertyDecl = 131,             /* propertyDecl  */
  YYSYMBOL_typeAnnOpt = 132,               /* typeAnnOpt  */
  YYSYMBOL_initOpt = 133,                  /* initOpt  */
  YYSYMBOL_type = 134,                     /* type  */
  YYSYMBOL_simpleType = 135,               /* simpleType  */
  YYSYMBOL_typeArgsOpt = 136,              /* typeArgsOpt  */
  YYSYMBOL_typeListOpt = 137,              /* typeListOpt  */
  YYSYMBOL_typeList = 138,                 /* typeList  */
  YYSYMBOL_block = 139,                    /* block  */
  YYSYMBOL_140_5 = 140,                    /* $@5  */
  YYSYMBOL_statements = 141,               /* statements  */
  YYSYMBOL_statement = 142,                /* statement  */
  YYSYMBOL_exprOpt = 143,                  /* exprOpt  */
  YYSYMBOL_iterationStatement = 144,       /* iterationStatement  */
  YYSYMBOL_145_6 = 145,                    /* $@6  */
  YYSYMBOL_controlBody = 146,              /* controlBody  */
  YYSYMBOL_expr = 147,                     /* expr  */
  YYSYMBOL_assignmentExpr = 148,           /* assignmentExpr  */
  YYSYMBOL_logicalOrExpr = 149,            /* logicalOrExpr  */
  YYSYMBOL_logicalAndExpr = 150,           /* logicalAndExpr  */
  YYSYMBOL_equalityExpr = 151,             /* equalityExpr  */
  YYSYMBOL_relationalExpr = 152,           /* relationalExpr  */
  YYSYMBOL_namedCheckExpr = 153,           /* namedCheckExpr  */
  YYSYMBOL_elvisExpr = 154,                /* elvisExpr  */
  YYSYMBOL_rangeExpr = 155,                /* rangeExpr  */
  YYSYMBOL_additiveExpr = 156,             /* additiveExpr  */
  YYSYMBOL_multiplicativeExpr = 157,       /* multiplicativeExpr  */
  YYSYMBOL_asExpr = 158,                   /* asExpr  */
  YYSYMBOL_unaryExpr = 159,                /* unaryExpr  */
  YYSYMBOL_postfixExpr = 160,              /* postfixExpr  */
  YYSYMBOL_primary = 161,                  /* primary  */
  YYSYMBOL_argListOpt = 162,               /* argListOpt  */
  YYSYMBOL_argList = 163,                  /* argList  */
  YYSYMBOL_ifExpr = 164,                   /* ifExpr  */
  YYSYMBOL_whenExpr = 165,                 /* whenExpr  */
  YYSYMBOL_whenSubjectOpt = 166,           /* whenSubjectOpt  */
  YYSYMBOL_whenEntries = 167,              /* whenEntries  */
  YYSYMBOL_whenEntry = 168,                /* whenEntry  */
  YYSYMBOL_whenCondList = 169,             /* whenCondList  */
  YYSYMBOL_whenCond = 170,                 /* whenCond  */
  YYSYMBOL_tryExpr = 171,                  /* tryExpr  */
  YYSYMBOL_finallyBlock = 172,             /* finallyBlock  */
  YYSYMBOL_catchList = 173,                /* catchList  */
  YYSYMBOL_catchClause = 174,              /* catchClause  */
  YYSYMBOL_175_7 = 175                     /* $@7  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int16 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  6
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   526

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  98
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  78
/* YYNRULES -- Number of rules.  */
#define YYNRULES  203
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  343

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   332


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    95,     2,     2,     2,    81,     2,     2,
      88,    89,    79,    77,    90,    78,    86,    80,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    91,    87,
      75,    74,    76,    94,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    96,     2,    97,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    92,     2,    93,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    82,
      83,    84,    85
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   123,   123,   132,   133,   137,   138,   142,   143,   147,
     148,   153,   154,   162,   163,   164,   165,   170,   171,   175,
     176,   177,   178,   179,   180,   181,   182,   183,   184,   185,
     186,   187,   188,   189,   190,   191,   192,   193,   194,   200,
     199,   213,   212,   229,   228,   244,   245,   249,   250,   254,
     255,   259,   268,   269,   270,   274,   275,   279,   280,   284,
     285,   289,   290,   294,   295,   300,   301,   311,   310,   333,
     334,   335,   343,   344,   348,   349,   353,   354,   358,   366,
     376,   389,   390,   394,   395,   400,   401,   402,   406,   407,
     411,   412,   416,   417,   421,   422,   427,   427,   437,   438,
     446,   448,   450,   452,   457,   459,   461,   466,   471,   476,
     477,   481,   487,   494,   493,   510,   511,   516,   520,   522,
     529,   536,   543,   550,   557,   567,   569,   574,   576,   581,
     583,   585,   590,   592,   594,   596,   598,   603,   605,   607,
     614,   624,   626,   631,   633,   638,   640,   642,   647,   649,
     651,   653,   658,   660,   667,   677,   679,   681,   683,   685,
     687,   692,   694,   700,   707,   713,   719,   721,   726,   731,
     736,   742,   747,   749,   751,   753,   755,   757,   759,   761,
     766,   767,   771,   776,   785,   792,   804,   814,   815,   820,
     821,   829,   835,   844,   849,   857,   862,   868,   874,   884,
     893,   898,   907,   906
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "IDENTIFIER",
  "INT_CONST", "FLOAT_CONST", "CHAR_CONST", "STRING_LITERAL", "BOOL_CONST",
  "KEYWORD_IMPORT", "KEYWORD_CLASS", "KEYWORD_INTERFACE", "KEYWORD_OBJECT",
  "KEYWORD_FUN", "KEYWORD_VAL", "KEYWORD_VAR", "KEYWORD_IF",
  "KEYWORD_ELSE", "KEYWORD_WHEN", "KEYWORD_FOR", "KEYWORD_WHILE",
  "KEYWORD_DO", "KEYWORD_RETURN", "KEYWORD_BREAK", "KEYWORD_CONTINUE",
  "KEYWORD_TRY", "KEYWORD_CATCH", "KEYWORD_FINALLY", "KEYWORD_THROW",
  "KEYWORD_THIS", "KEYWORD_PACKAGE", "KEYWORD_IS", "KEYWORD_NOT_IS",
  "KEYWORD_AS", "OP_AS_SAFE", "NULL_CONST", "KEYWORD_IN", "MOD_PUBLIC",
  "MOD_PRIVATE", "MOD_PROTECTED", "MOD_INTERNAL", "MOD_ABSTRACT",
  "MOD_FINAL", "MOD_OPEN", "MOD_OVERRIDE", "MOD_CONST", "MOD_LATEINIT",
  "MOD_ENUM", "MOD_SEALED", "MOD_DATA", "MOD_INNER", "MOD_INLINE",
  "MOD_SUSPEND", "MOD_OPERATOR", "MOD_VARARG", "MOD_ANNOTATION",
  "MOD_INFIX", "OP_EQ", "OP_NOT_EQ", "OP_LE", "OP_GE", "OP_AND", "OP_OR",
  "OP_ARROW", "OP_SAFE_NAV", "OP_ELVIS", "OP_RANGE", "OP_ADD_ASSIGN",
  "OP_SUB_ASSIGN", "OP_MUL_ASSIGN", "OP_DIV_ASSIGN", "OP_MOD_ASSIGN",
  "OP_INCR", "OP_DECR", "'='", "'<'", "'>'", "'+'", "'-'", "'*'", "'/'",
  "'%'", "UMINUS", "PREFIX", "POSTFIX", "LOWER_THAN_ELSE", "'.'", "';'",
  "'('", "')'", "','", "':'", "'{'", "'}'", "'?'", "'!'", "'['", "']'",
  "$accept", "kotlinFile", "packageHeaderOpt", "importList",
  "qualifiedName", "semiOpt", "topLevelList", "declaration", "modifiers",
  "modifier", "classDecl", "$@1", "$@2", "objectDecl", "$@3",
  "primaryCtorOpt", "classParamListOpt", "classParamList", "classParam",
  "valVarOpt", "defaultOpt", "superTypesOpt", "superTypeList", "superType",
  "classBodyOpt", "memberList", "funDecl", "@4", "funBody", "retTypeOpt",
  "paramListOpt", "paramList", "param", "propertyDecl", "typeAnnOpt",
  "initOpt", "type", "simpleType", "typeArgsOpt", "typeListOpt",
  "typeList", "block", "$@5", "statements", "statement", "exprOpt",
  "iterationStatement", "$@6", "controlBody", "expr", "assignmentExpr",
  "logicalOrExpr", "logicalAndExpr", "equalityExpr", "relationalExpr",
  "namedCheckExpr", "elvisExpr", "rangeExpr", "additiveExpr",
  "multiplicativeExpr", "asExpr", "unaryExpr", "postfixExpr", "primary",
  "argListOpt", "argList", "ifExpr", "whenExpr", "whenSubjectOpt",
  "whenEntries", "whenEntry", "whenCondList", "whenCond", "tryExpr",
  "finallyBlock", "catchList", "catchClause", "$@7", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-246)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-75)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      -9,    13,    32,  -246,  -246,   -36,  -246,    38,    76,  -246,
    -246,    13,    89,  -246,   -36,    45,   407,  -246,  -246,  -246,
    -246,  -246,  -246,   110,   130,   134,   139,   140,   148,  -246,
    -246,  -246,  -246,  -246,  -246,  -246,  -246,  -246,  -246,  -246,
    -246,  -246,  -246,  -246,  -246,  -246,  -246,  -246,  -246,  -246,
      64,  -246,  -246,    65,    63,    63,    66,  -246,    67,    67,
      78,     6,    82,    82,   470,    79,    81,  -246,    67,     6,
      80,    80,   360,    85,    83,  -246,   100,     6,  -246,   -74,
     279,  -246,  -246,  -246,  -246,   175,  -246,  -246,    80,    90,
    -246,    94,  -246,  -246,  -246,    92,    93,  -246,     6,  -246,
    -246,    96,    98,   183,  -246,  -246,  -246,  -246,  -246,  -246,
    -246,   101,   103,   102,  -246,  -246,   279,   279,   279,   279,
     279,   279,  -246,  -246,   131,   135,    24,    26,    10,   127,
     129,    22,   -16,    84,  -246,   -12,  -246,  -246,  -246,  -246,
     106,  -246,  -246,     6,   279,   105,     6,     6,  -246,  -246,
     -45,   136,     6,   100,   279,   279,   108,  -246,    95,  -246,
     -58,  -246,  -246,  -246,   112,  -246,   279,   279,   279,   279,
     279,   279,   279,   279,     6,     6,   279,   279,   279,   279,
     279,   279,   279,   279,     6,     6,   200,   279,   279,   279,
     279,   279,  -246,  -246,   279,   201,   279,   279,     6,  -246,
    -246,   117,   118,  -246,    45,   133,  -246,   -63,  -246,     6,
    -246,  -246,   120,   121,  -246,  -246,   123,   102,  -246,    95,
    -246,  -246,   135,    24,    26,    26,    10,    10,    10,    10,
    -246,  -246,   127,   129,    22,   -16,   -16,    84,    84,    84,
    -246,  -246,  -246,  -246,  -246,  -246,  -246,  -246,  -246,  -246,
     126,   115,   133,  -246,   279,  -246,   279,  -246,   279,  -246,
    -246,  -246,   141,  -246,    19,   240,   214,  -246,  -246,  -246,
    -246,  -246,  -246,  -246,  -246,  -246,   128,   132,   141,   279,
      45,    45,   279,  -246,   427,    45,    45,  -246,  -246,  -246,
     204,    45,   159,  -246,  -246,  -246,   -50,  -246,  -246,  -246,
     143,   220,   279,   206,    45,  -246,  -246,  -246,    45,  -246,
    -246,   141,  -246,   141,   141,   279,     6,   188,   142,   144,
    -246,  -246,  -246,    45,    45,  -246,   146,   279,   141,   279,
    -246,  -246,  -246,   150,  -246,   151,   102,  -246,    45,  -246,
     141,  -246,  -246
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       3,     0,     0,     5,     7,     9,     1,    11,     0,    10,
       4,     0,    17,     8,     9,     9,     0,    13,    14,    15,
      16,     6,    12,     0,     0,     0,     0,     0,     0,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    18,
      45,    41,    43,     0,    81,    81,    17,    39,    57,    57,
      17,     0,    83,    83,    52,     0,    48,    49,    57,     0,
      63,    63,     0,     0,    75,    76,    90,    92,    82,    85,
       0,    79,    80,    53,    54,     0,    46,    17,    63,    58,
      59,    61,    65,    42,    44,     0,    72,    17,     0,    88,
      94,     0,    93,     0,    86,   168,   169,   170,   171,   172,
     173,     0,   187,     0,   175,   174,     0,     0,     0,     0,
       0,     0,    84,   117,   118,   125,   127,   129,   132,   137,
     141,   143,   145,   148,   152,   155,   161,   179,   177,   178,
       0,    50,    40,     0,   180,    17,     0,     0,    67,    77,
       0,     0,     0,    90,     0,     0,     0,    96,     0,   159,
     155,   160,   157,   156,     0,   158,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   166,   167,     0,     0,   180,     0,     0,    60,
     182,     0,   181,    64,     9,    55,    73,    69,    91,     0,
      95,    89,     0,     0,   189,    98,     0,     0,   197,   196,
     200,   176,   126,   128,   130,   131,   135,   136,   133,   134,
     139,   140,   138,   142,   144,   146,   147,   149,   150,   151,
     153,   154,   163,   120,   121,   122,   123,   124,   119,   162,
       0,     0,    55,    62,     0,    66,     0,    78,     0,    68,
      70,    87,    17,   188,     0,    17,     0,   199,   198,   201,
     164,   165,    51,   183,    56,    71,     0,     0,    17,   109,
       9,     9,     0,   108,     0,     9,     9,   115,   116,   102,
     184,     9,     0,   186,   195,   190,     0,   193,    97,    99,
       0,     0,     0,     0,     9,   110,   104,   105,     9,   101,
     100,    17,   107,    17,    17,     0,     0,     0,     0,     0,
     103,   106,   185,     9,     9,   194,     0,     0,    17,     0,
     192,   191,   202,     0,   111,     0,     0,   113,     9,   203,
      17,   112,   114
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -246,  -246,  -246,  -246,   219,   -14,  -246,    97,    -7,  -246,
    -246,  -246,  -246,  -246,  -246,  -246,  -246,  -246,   154,  -246,
     -15,   -49,  -246,   111,   -54,  -246,    -5,  -246,  -246,  -246,
    -246,  -246,   152,    -4,   196,   190,   -59,  -246,   125,  -246,
     157,  -109,  -246,  -246,     5,  -246,  -246,  -246,  -245,   -77,
     -60,  -246,   107,   109,   -33,   -67,   104,   114,   122,   -56,
     -72,   -46,   213,  -246,   119,  -246,  -246,  -246,  -246,  -246,
    -246,  -246,   -41,  -246,    60,  -246,    62,  -246
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     2,     3,     7,     5,    10,    12,    15,   284,    49,
      17,    68,    58,    18,    59,    57,    65,    66,    67,    85,
     257,    70,    89,    90,    93,   145,   285,   207,   259,   148,
      73,    74,    75,   286,    62,    81,    91,    79,    99,   101,
     102,   287,   215,   265,   288,   304,   289,   340,   290,   291,
     123,   124,   125,   126,   127,   128,   129,   130,   131,   132,
     133,   134,   135,   136,   201,   202,   137,   138,   156,   264,
     295,   296,   297,   139,   218,   219,   220,   336
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      21,    22,    78,   122,   158,    16,   186,    19,    20,    76,
      71,   258,   103,   314,   192,   193,     4,    94,   100,    88,
     104,     1,   105,   106,   107,   108,   109,   110,   195,   157,
     196,   208,     6,   303,   142,   111,   292,   112,   197,   100,
     315,   174,   175,   164,   113,   152,   176,    11,   114,    64,
       8,     9,   186,    72,   115,   187,   188,   189,   190,   191,
     192,   193,   194,   181,   182,   183,   322,   200,   323,   324,
     159,   161,   162,   163,   195,   165,   196,   212,   213,    13,
      64,   168,   169,   334,   197,   170,   171,   205,   206,    -2,
      72,   116,   117,   210,    77,   342,   118,   119,   260,   179,
     180,   172,   173,   226,   227,   228,   229,   120,   267,   237,
     238,   239,   293,    50,   121,   230,   231,   184,   185,   200,
     251,   216,   217,   235,   236,   240,   241,   243,   244,   245,
     246,   247,     9,    51,   248,   224,   225,    52,    16,   252,
      19,    20,    53,    54,   105,   106,   107,   108,   109,   110,
     261,    55,    56,    60,    61,   -47,    80,   111,    69,   112,
     276,   277,   278,   279,   280,   281,   113,   -74,    86,   282,
     114,    87,    92,    97,    96,    98,   115,   273,   140,   274,
     143,   275,   144,   146,   147,   151,   153,   294,   152,   154,
     255,   155,   177,   166,   157,   178,   167,   198,   203,   209,
     214,   221,   305,   242,   249,   308,   253,   256,   254,   262,
     263,   266,   271,   116,   117,   270,   301,   300,   118,   119,
     302,   311,   313,   317,   327,   318,   319,   339,   283,   120,
      14,   328,   329,   157,   316,   332,   121,   272,   294,   337,
     338,   141,   204,   105,   106,   107,   108,   109,   110,   149,
     333,    63,   335,    82,   199,   150,   111,   326,   112,   276,
     277,   278,   279,   280,   281,   113,   306,   307,   282,   114,
     299,   309,   310,   222,   325,   115,   223,   312,   211,   268,
     232,   269,   105,   106,   107,   108,   109,   110,     0,     0,
     320,   233,     0,     0,   321,   111,     0,   112,     0,     0,
     234,     0,     0,     0,   113,     0,     0,     0,   114,   330,
     331,     0,   116,   117,   115,   250,     0,   118,   119,     0,
       0,     0,     0,     0,   341,     0,     0,   283,   120,   160,
     160,   160,   160,   298,   160,   121,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   116,   117,     0,     0,     0,   118,   119,     0,     0,
       0,     0,     0,    95,     0,     0,     0,   120,     0,     0,
       0,     0,     0,     0,   121,     0,     0,     0,     0,   160,
     160,   160,   160,   160,   160,   160,   160,     0,     0,   160,
     160,   160,   160,   160,   160,   160,   160,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    47,    48,    23,    24,    25,
      26,    27,    28,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      26,    27,    28,     0,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    83,    84,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    47,    48
};

static const yytype_int16 yycheck[] =
{
      14,    15,    61,    80,   113,    12,    64,    12,    12,     3,
      59,    74,    86,    63,    72,    73,     3,    71,    77,    68,
      94,    30,     3,     4,     5,     6,     7,     8,    86,    92,
      88,    76,     0,   278,    88,    16,    17,    18,    96,    98,
      90,    31,    32,   120,    25,    90,    36,     9,    29,    56,
      86,    87,    64,    60,    35,    67,    68,    69,    70,    71,
      72,    73,    74,    79,    80,    81,   311,   144,   313,   314,
     116,   117,   118,   119,    86,   121,    88,   154,   155,     3,
      87,    57,    58,   328,    96,    59,    60,   146,   147,     0,
      97,    72,    73,   152,    88,   340,    77,    78,   207,    77,
      78,    75,    76,   170,   171,   172,   173,    88,   217,   181,
     182,   183,    93,     3,    95,   174,   175,    33,    34,   196,
     197,    26,    27,   179,   180,   184,   185,   187,   188,   189,
     190,   191,    87,     3,   194,   168,   169,     3,   145,   198,
     145,   145,     3,     3,     3,     4,     5,     6,     7,     8,
     209,     3,    88,    88,    91,    89,    74,    16,    91,    18,
      19,    20,    21,    22,    23,    24,    25,    89,    89,    28,
      29,    90,    92,    90,    89,    75,    35,   254,     3,   256,
      90,   258,    88,    91,    91,    89,     3,   264,    90,    88,
     204,    88,    65,    62,    92,    66,    61,    91,    93,    63,
      92,    89,   279,     3,     3,   282,    89,    74,    90,    89,
      89,    88,    97,    72,    73,    89,    88,     3,    77,    78,
      88,    17,    63,     3,    36,   302,    20,   336,    87,    88,
      11,    89,    88,    92,    91,    89,    95,   252,   315,    89,
      89,    87,   145,     3,     4,     5,     6,     7,     8,    97,
     327,    55,   329,    63,   143,    98,    16,   316,    18,    19,
      20,    21,    22,    23,    24,    25,   280,   281,    28,    29,
     265,   285,   286,   166,   315,    35,   167,   291,   153,   219,
     176,   219,     3,     4,     5,     6,     7,     8,    -1,    -1,
     304,   177,    -1,    -1,   308,    16,    -1,    18,    -1,    -1,
     178,    -1,    -1,    -1,    25,    -1,    -1,    -1,    29,   323,
     324,    -1,    72,    73,    35,   196,    -1,    77,    78,    -1,
      -1,    -1,    -1,    -1,   338,    -1,    -1,    87,    88,   116,
     117,   118,   119,    93,   121,    95,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    72,    73,    -1,    -1,    -1,    77,    78,    -1,    -1,
      -1,    -1,    -1,     3,    -1,    -1,    -1,    88,    -1,    -1,
      -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,    -1,   166,
     167,   168,   169,   170,   171,   172,   173,    -1,    -1,   176,
     177,   178,   179,   180,   181,   182,   183,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    10,    11,    12,
      13,    14,    15,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      13,    14,    15,    -1,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    46,    47,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    46,    47,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    14,    15,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    30,    99,   100,     3,   102,     0,   101,    86,    87,
     103,     9,   104,     3,   102,   105,   106,   108,   111,   124,
     131,   103,   103,    10,    11,    12,    13,    14,    15,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    46,    47,
      48,    49,    50,    51,    52,    53,    54,    55,    56,   107,
       3,     3,     3,     3,     3,     3,    88,   113,   110,   112,
      88,    91,   132,   132,   106,   114,   115,   116,   109,    91,
     119,   119,   106,   128,   129,   130,     3,    88,   134,   135,
      74,   133,   133,    14,    15,   117,    89,    90,   119,   120,
     121,   134,    92,   122,   122,     3,    89,    90,    75,   136,
     134,   137,   138,    86,    94,     3,     4,     5,     6,     7,
       8,    16,    18,    25,    29,    35,    72,    73,    77,    78,
      88,    95,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   164,   165,   171,
       3,   116,   122,    90,    88,   123,    91,    91,   127,   130,
     138,    89,    90,     3,    88,    88,   166,    92,   139,   159,
     160,   159,   159,   159,   147,   159,    62,    61,    57,    58,
      59,    60,    75,    76,    31,    32,    36,    65,    66,    77,
      78,    79,    80,    81,    33,    34,    64,    67,    68,    69,
      70,    71,    72,    73,    74,    86,    88,    96,    91,   121,
     147,   162,   163,    93,   105,   134,   134,   125,    76,    63,
     134,   136,   147,   147,    92,   140,    26,    27,   172,   173,
     174,    89,   150,   151,   152,   152,   153,   153,   153,   153,
     134,   134,   154,   155,   156,   157,   157,   158,   158,   158,
     134,   134,     3,   148,   148,   148,   148,   148,   148,     3,
     162,   147,   134,    89,    90,   103,    74,   118,    74,   126,
     139,   134,    89,    89,   167,   141,    88,   139,   172,   174,
      89,    97,   118,   147,   147,   147,    19,    20,    21,    22,
      23,    24,    28,    87,   106,   124,   131,   139,   142,   144,
     146,   147,    17,    93,   147,   168,   169,   170,    93,   142,
       3,    88,    88,   146,   143,   147,   103,   103,   147,   103,
     103,    17,   103,    63,    63,    90,    91,     3,   147,    20,
     103,   103,   146,   146,   146,   170,   134,    36,    89,    88,
     103,   103,    89,   147,   146,   147,   175,    89,    89,   139,
     145,   103,   146
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_uint8 yyr1[] =
{
       0,    98,    99,   100,   100,   101,   101,   102,   102,   103,
     103,   104,   104,   105,   105,   105,   105,   106,   106,   107,
     107,   107,   107,   107,   107,   107,   107,   107,   107,   107,
     107,   107,   107,   107,   107,   107,   107,   107,   107,   109,
     108,   110,   108,   112,   111,   113,   113,   114,   114,   115,
     115,   116,   117,   117,   117,   118,   118,   119,   119,   120,
     120,   121,   121,   122,   122,   123,   123,   125,   124,   126,
     126,   126,   127,   127,   128,   128,   129,   129,   130,   131,
     131,   132,   132,   133,   133,   134,   134,   134,   135,   135,
     136,   136,   137,   137,   138,   138,   140,   139,   141,   141,
     142,   142,   142,   142,   142,   142,   142,   142,   142,   143,
     143,   144,   144,   145,   144,   146,   146,   147,   148,   148,
     148,   148,   148,   148,   148,   149,   149,   150,   150,   151,
     151,   151,   152,   152,   152,   152,   152,   153,   153,   153,
     153,   154,   154,   155,   155,   156,   156,   156,   157,   157,
     157,   157,   158,   158,   158,   159,   159,   159,   159,   159,
     159,   160,   160,   160,   160,   160,   160,   160,   161,   161,
     161,   161,   161,   161,   161,   161,   161,   161,   161,   161,
     162,   162,   163,   163,   164,   164,   165,   166,   166,   167,
     167,   168,   168,   169,   169,   170,   171,   171,   171,   172,
     173,   173,   175,   174
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     3,     0,     3,     0,     4,     1,     3,     0,
       1,     0,     3,     1,     1,     1,     1,     0,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     0,
       7,     0,     6,     0,     6,     0,     3,     0,     1,     1,
       3,     6,     0,     1,     1,     0,     2,     0,     2,     1,
       3,     1,     4,     0,     3,     0,     3,     0,     9,     0,
       1,     2,     0,     2,     0,     1,     1,     3,     5,     5,
       5,     0,     2,     0,     2,     1,     2,     5,     2,     4,
       0,     3,     0,     1,     1,     3,     0,     4,     0,     2,
       2,     2,     1,     3,     2,     2,     3,     2,     1,     0,
       1,     5,     7,     0,     8,     1,     1,     1,     1,     3,
       3,     3,     3,     3,     3,     1,     3,     1,     3,     1,
       3,     3,     1,     3,     3,     3,     3,     1,     3,     3,
       3,     1,     3,     1,     3,     1,     3,     3,     1,     3,
       3,     3,     1,     3,     3,     1,     2,     2,     2,     2,
       2,     1,     3,     3,     4,     4,     2,     2,     1,     1,
       1,     1,     1,     1,     1,     1,     3,     1,     1,     1,
       0,     1,     1,     3,     5,     7,     5,     0,     3,     0,
       2,     4,     4,     1,     3,     1,     3,     3,     4,     2,
       1,     2,     0,     8
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  switch (yykind)
    {
    case YYSYMBOL_IDENTIFIER: /* IDENTIFIER  */
#line 60 "parser.y"
         { fprintf(yyo, "%s", ((*yyvaluep).str) ? ((*yyvaluep).str) : ""); }
#line 1289 "parser.tab.c"
        break;

    case YYSYMBOL_INT_CONST: /* INT_CONST  */
#line 60 "parser.y"
         { fprintf(yyo, "%s", ((*yyvaluep).str) ? ((*yyvaluep).str) : ""); }
#line 1295 "parser.tab.c"
        break;

    case YYSYMBOL_FLOAT_CONST: /* FLOAT_CONST  */
#line 60 "parser.y"
         { fprintf(yyo, "%s", ((*yyvaluep).str) ? ((*yyvaluep).str) : ""); }
#line 1301 "parser.tab.c"
        break;

    case YYSYMBOL_CHAR_CONST: /* CHAR_CONST  */
#line 60 "parser.y"
         { fprintf(yyo, "%s", ((*yyvaluep).str) ? ((*yyvaluep).str) : ""); }
#line 1307 "parser.tab.c"
        break;

    case YYSYMBOL_STRING_LITERAL: /* STRING_LITERAL  */
#line 60 "parser.y"
         { fprintf(yyo, "%s", ((*yyvaluep).str) ? ((*yyvaluep).str) : ""); }
#line 1313 "parser.tab.c"
        break;

    case YYSYMBOL_BOOL_CONST: /* BOOL_CONST  */
#line 60 "parser.y"
         { fprintf(yyo, "%s", ((*yyvaluep).str) ? ((*yyvaluep).str) : ""); }
#line 1319 "parser.tab.c"
        break;

      default:
        break;
    }
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      yyerror_range[1] = yylloc;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* kotlinFile: packageHeaderOpt importList topLevelList  */
#line 124 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_PROGRAM, (yylsp[-2]).first_line ? (yylsp[-2]).first_line : 1);
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
            ast_root = (yyval.ast);
        }
#line 1742 "parser.tab.c"
    break;

  case 11: /* topLevelList: %empty  */
#line 153 "parser.y"
        { (yyval.ast) = ast_new_node(NODE_DECL_LIST, 0); }
#line 1748 "parser.tab.c"
    break;

  case 12: /* topLevelList: topLevelList declaration semiOpt  */
#line 155 "parser.y"
        {
            (yyval.ast) = (yyvsp[-2].ast);
            if ((yyvsp[-1].ast)) ast_add_child((yyval.ast), (yyvsp[-1].ast));
        }
#line 1757 "parser.tab.c"
    break;

  case 13: /* declaration: classDecl  */
#line 162 "parser.y"
                    { (yyval.ast) = (yyvsp[0].ast); }
#line 1763 "parser.tab.c"
    break;

  case 14: /* declaration: objectDecl  */
#line 163 "parser.y"
                    { (yyval.ast) = (yyvsp[0].ast); }
#line 1769 "parser.tab.c"
    break;

  case 15: /* declaration: funDecl  */
#line 164 "parser.y"
                    { (yyval.ast) = (yyvsp[0].ast); }
#line 1775 "parser.tab.c"
    break;

  case 16: /* declaration: propertyDecl  */
#line 165 "parser.y"
                    { (yyval.ast) = (yyvsp[0].ast); }
#line 1781 "parser.tab.c"
    break;

  case 17: /* modifiers: %empty  */
#line 170 "parser.y"
                           { (yyval.ival) = 0; }
#line 1787 "parser.tab.c"
    break;

  case 18: /* modifiers: modifiers modifier  */
#line 171 "parser.y"
                           { (yyval.ival) = (yyvsp[-1].ival) | (yyvsp[0].ival); }
#line 1793 "parser.tab.c"
    break;

  case 19: /* modifier: MOD_PUBLIC  */
#line 175 "parser.y"
                     { (yyval.ival) = MODF_PUBLIC; }
#line 1799 "parser.tab.c"
    break;

  case 20: /* modifier: MOD_PRIVATE  */
#line 176 "parser.y"
                     { (yyval.ival) = MODF_PRIVATE; }
#line 1805 "parser.tab.c"
    break;

  case 21: /* modifier: MOD_PROTECTED  */
#line 177 "parser.y"
                     { (yyval.ival) = MODF_PROTECTED; }
#line 1811 "parser.tab.c"
    break;

  case 22: /* modifier: MOD_INTERNAL  */
#line 178 "parser.y"
                     { (yyval.ival) = MODF_INTERNAL; }
#line 1817 "parser.tab.c"
    break;

  case 23: /* modifier: MOD_ABSTRACT  */
#line 179 "parser.y"
                     { (yyval.ival) = MODF_ABSTRACT; }
#line 1823 "parser.tab.c"
    break;

  case 24: /* modifier: MOD_FINAL  */
#line 180 "parser.y"
                     { (yyval.ival) = MODF_FINAL; }
#line 1829 "parser.tab.c"
    break;

  case 25: /* modifier: MOD_OPEN  */
#line 181 "parser.y"
                     { (yyval.ival) = MODF_OPEN; }
#line 1835 "parser.tab.c"
    break;

  case 26: /* modifier: MOD_OVERRIDE  */
#line 182 "parser.y"
                     { (yyval.ival) = MODF_OVERRIDE; }
#line 1841 "parser.tab.c"
    break;

  case 27: /* modifier: MOD_CONST  */
#line 183 "parser.y"
                     { (yyval.ival) = MODF_CONST; }
#line 1847 "parser.tab.c"
    break;

  case 28: /* modifier: MOD_LATEINIT  */
#line 184 "parser.y"
                     { (yyval.ival) = MODF_LATEINIT; }
#line 1853 "parser.tab.c"
    break;

  case 29: /* modifier: MOD_ENUM  */
#line 185 "parser.y"
                     { (yyval.ival) = MODF_ENUM; }
#line 1859 "parser.tab.c"
    break;

  case 30: /* modifier: MOD_SEALED  */
#line 186 "parser.y"
                     { (yyval.ival) = MODF_SEALED; }
#line 1865 "parser.tab.c"
    break;

  case 31: /* modifier: MOD_DATA  */
#line 187 "parser.y"
                     { (yyval.ival) = MODF_DATA; }
#line 1871 "parser.tab.c"
    break;

  case 32: /* modifier: MOD_INNER  */
#line 188 "parser.y"
                     { (yyval.ival) = MODF_INNER; }
#line 1877 "parser.tab.c"
    break;

  case 33: /* modifier: MOD_INLINE  */
#line 189 "parser.y"
                     { (yyval.ival) = MODF_INLINE; }
#line 1883 "parser.tab.c"
    break;

  case 34: /* modifier: MOD_SUSPEND  */
#line 190 "parser.y"
                     { (yyval.ival) = MODF_SUSPEND; }
#line 1889 "parser.tab.c"
    break;

  case 35: /* modifier: MOD_OPERATOR  */
#line 191 "parser.y"
                     { (yyval.ival) = MODF_OPERATOR; }
#line 1895 "parser.tab.c"
    break;

  case 36: /* modifier: MOD_VARARG  */
#line 192 "parser.y"
                     { (yyval.ival) = MODF_VARARG; }
#line 1901 "parser.tab.c"
    break;

  case 37: /* modifier: MOD_ANNOTATION  */
#line 193 "parser.y"
                     { (yyval.ival) = MODF_ANNOTATION; }
#line 1907 "parser.tab.c"
    break;

  case 38: /* modifier: MOD_INFIX  */
#line 194 "parser.y"
                     { (yyval.ival) = MODF_INFIX; }
#line 1913 "parser.tab.c"
    break;

  case 39: /* $@1: %empty  */
#line 200 "parser.y"
        {
            set_decl_line((yylsp[-1]).first_line);
            insert_symbol((yyvsp[-1].str), create_base_type((yyvsp[-1].str), NULL), SYM_CLASS, (yyvsp[-3].ival));
            enter_class_scopes((yyvsp[-1].str), (yyvsp[0].sym));
        }
#line 1923 "parser.tab.c"
    break;

  case 40: /* classDecl: modifiers KEYWORD_CLASS IDENTIFIER primaryCtorOpt $@1 superTypesOpt classBodyOpt  */
#line 206 "parser.y"
        {
            leave_class_scopes();
            (yyval.ast) = ast_new_node(NODE_CLASS_DECL, (yylsp[-4]).first_line);
            (yyval.ast)->name = strdup((yyvsp[-4].str));
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 1934 "parser.tab.c"
    break;

  case 41: /* $@2: %empty  */
#line 213 "parser.y"
        {
            set_decl_line((yylsp[0]).first_line);
            insert_symbol((yyvsp[0].str), create_base_type((yyvsp[0].str), NULL), SYM_INTERFACE, (yyvsp[-2].ival));
            enter_scope(SCOPE_CLASS, (yyvsp[0].str));
        }
#line 1944 "parser.tab.c"
    break;

  case 42: /* classDecl: modifiers KEYWORD_INTERFACE IDENTIFIER $@2 superTypesOpt classBodyOpt  */
#line 219 "parser.y"
        {
            leave_scope();
            (yyval.ast) = ast_new_node(NODE_INTERFACE_DECL, (yylsp[-3]).first_line);
            (yyval.ast)->name = strdup((yyvsp[-3].str));
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 1955 "parser.tab.c"
    break;

  case 43: /* $@3: %empty  */
#line 229 "parser.y"
        {
            set_decl_line((yylsp[0]).first_line);
            insert_symbol((yyvsp[0].str), create_base_type((yyvsp[0].str), NULL), SYM_OBJECT, (yyvsp[-2].ival));
            enter_scope(SCOPE_CLASS, (yyvsp[0].str));
        }
#line 1965 "parser.tab.c"
    break;

  case 44: /* objectDecl: modifiers KEYWORD_OBJECT IDENTIFIER $@3 superTypesOpt classBodyOpt  */
#line 235 "parser.y"
        {
            leave_scope();
            (yyval.ast) = ast_new_node(NODE_OBJECT_DECL, (yylsp[-3]).first_line);
            (yyval.ast)->name = strdup((yyvsp[-3].str));
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 1976 "parser.tab.c"
    break;

  case 45: /* primaryCtorOpt: %empty  */
#line 244 "parser.y"
                                    { (yyval.sym) = NULL; }
#line 1982 "parser.tab.c"
    break;

  case 46: /* primaryCtorOpt: '(' classParamListOpt ')'  */
#line 245 "parser.y"
                                    { (yyval.sym) = (yyvsp[-1].sym); }
#line 1988 "parser.tab.c"
    break;

  case 47: /* classParamListOpt: %empty  */
#line 249 "parser.y"
                                    { (yyval.sym) = NULL; }
#line 1994 "parser.tab.c"
    break;

  case 48: /* classParamListOpt: classParamList  */
#line 250 "parser.y"
                                    { (yyval.sym) = (yyvsp[0].sym); }
#line 2000 "parser.tab.c"
    break;

  case 49: /* classParamList: classParam  */
#line 254 "parser.y"
                                    { (yyval.sym) = (yyvsp[0].sym); }
#line 2006 "parser.tab.c"
    break;

  case 50: /* classParamList: classParamList ',' classParam  */
#line 255 "parser.y"
                                    { (yyval.sym) = append_symbol((yyvsp[-2].sym), (yyvsp[0].sym)); }
#line 2012 "parser.tab.c"
    break;

  case 51: /* classParam: modifiers valVarOpt IDENTIFIER ':' type defaultOpt  */
#line 260 "parser.y"
        {
            SymbolKind k = ((yyvsp[-4].ival) == 1) ? SYM_VAL : ((yyvsp[-4].ival) == 2) ? SYM_VAR : SYM_PARAM;
            set_decl_line((yylsp[-3]).first_line);
            (yyval.sym) = create_symbol((yyvsp[-3].str), (yyvsp[-1].type), k, (yyvsp[-5].ival));
        }
#line 2022 "parser.tab.c"
    break;

  case 52: /* valVarOpt: %empty  */
#line 268 "parser.y"
                    { (yyval.ival) = 0; }
#line 2028 "parser.tab.c"
    break;

  case 53: /* valVarOpt: KEYWORD_VAL  */
#line 269 "parser.y"
                    { (yyval.ival) = 1; }
#line 2034 "parser.tab.c"
    break;

  case 54: /* valVarOpt: KEYWORD_VAR  */
#line 270 "parser.y"
                    { (yyval.ival) = 2; }
#line 2040 "parser.tab.c"
    break;

  case 55: /* defaultOpt: %empty  */
#line 274 "parser.y"
                    { (yyval.ast) = NULL; }
#line 2046 "parser.tab.c"
    break;

  case 56: /* defaultOpt: '=' expr  */
#line 275 "parser.y"
                    { (yyval.ast) = (yyvsp[0].ast); }
#line 2052 "parser.tab.c"
    break;

  case 63: /* classBodyOpt: %empty  */
#line 294 "parser.y"
                             { (yyval.ast) = NULL; }
#line 2058 "parser.tab.c"
    break;

  case 64: /* classBodyOpt: '{' memberList '}'  */
#line 295 "parser.y"
                           { (yyval.ast) = (yyvsp[-1].ast); }
#line 2064 "parser.tab.c"
    break;

  case 65: /* memberList: %empty  */
#line 300 "parser.y"
        { (yyval.ast) = ast_new_node(NODE_DECL_LIST, 0); }
#line 2070 "parser.tab.c"
    break;

  case 66: /* memberList: memberList declaration semiOpt  */
#line 302 "parser.y"
        {
            (yyval.ast) = (yyvsp[-2].ast);
            if ((yyvsp[-1].ast)) ast_add_child((yyval.ast), (yyvsp[-1].ast));
        }
#line 2079 "parser.tab.c"
    break;

  case 67: /* @4: %empty  */
#line 311 "parser.y"
        {
            set_decl_line((yylsp[-4]).first_line);
            (yyval.sym) = declare_function((yyvsp[-4].str), (yyvsp[-2].sym), (yyvsp[0].type), (yyvsp[-6].ival));
            enter_scope(SCOPE_FUNCTION, (yyvsp[-4].str));
            add_parameters_to_scope((yyvsp[-2].sym));
        }
#line 2090 "parser.tab.c"
    break;

  case 68: /* funDecl: modifiers KEYWORD_FUN IDENTIFIER '(' paramListOpt ')' retTypeOpt @4 funBody  */
#line 318 "parser.y"
        {
            Symbol *f = (yyvsp[-1].sym);
            if (f && !f->type && (yyvsp[0].ast) && (yyvsp[0].ast)->type == NODE_BLOCK)
                f->type = create_base_type("Unit", NULL);
            leave_scope();

            (yyval.ast) = ast_new_node(NODE_FUN_DECL, (yylsp[-6]).first_line);
            (yyval.ast)->name = strdup((yyvsp[-6].str));
            (yyval.ast)->type_name = type_str((yyvsp[-2].type));
            ast_add_child((yyval.ast), params_to_ast((yyvsp[-4].sym), (yylsp[-6]).first_line));
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));        /* the body (was dropped before) */
        }
#line 2107 "parser.tab.c"
    break;

  case 69: /* funBody: %empty  */
#line 333 "parser.y"
                    { (yyval.ast) = NULL; }
#line 2113 "parser.tab.c"
    break;

  case 70: /* funBody: block  */
#line 334 "parser.y"
                    { (yyval.ast) = (yyvsp[0].ast); }
#line 2119 "parser.tab.c"
    break;

  case 71: /* funBody: '=' expr  */
#line 335 "parser.y"
                    {
                        /* fun f() = e   ==   fun f() { return e } */
                        (yyval.ast) = ast_new_node(NODE_RETURN_STMT, (yylsp[-1]).first_line);
                        if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
                    }
#line 2129 "parser.tab.c"
    break;

  case 72: /* retTypeOpt: %empty  */
#line 343 "parser.y"
                    { (yyval.type) = NULL; }
#line 2135 "parser.tab.c"
    break;

  case 73: /* retTypeOpt: ':' type  */
#line 344 "parser.y"
                    { (yyval.type) = (yyvsp[0].type); }
#line 2141 "parser.tab.c"
    break;

  case 74: /* paramListOpt: %empty  */
#line 348 "parser.y"
                    { (yyval.sym) = NULL; }
#line 2147 "parser.tab.c"
    break;

  case 75: /* paramListOpt: paramList  */
#line 349 "parser.y"
                    { (yyval.sym) = (yyvsp[0].sym); }
#line 2153 "parser.tab.c"
    break;

  case 76: /* paramList: param  */
#line 353 "parser.y"
                            { (yyval.sym) = (yyvsp[0].sym); }
#line 2159 "parser.tab.c"
    break;

  case 77: /* paramList: paramList ',' param  */
#line 354 "parser.y"
                            { (yyval.sym) = append_symbol((yyvsp[-2].sym), (yyvsp[0].sym)); }
#line 2165 "parser.tab.c"
    break;

  case 78: /* param: modifiers IDENTIFIER ':' type defaultOpt  */
#line 359 "parser.y"
        {
            set_decl_line((yylsp[-3]).first_line);
            (yyval.sym) = create_symbol((yyvsp[-3].str), (yyvsp[-1].type), SYM_PARAM, (yyvsp[-4].ival) | ((yyvsp[0].ast) ? SEM_PARAM_DEFAULT : 0));
        }
#line 2174 "parser.tab.c"
    break;

  case 79: /* propertyDecl: modifiers KEYWORD_VAL IDENTIFIER typeAnnOpt initOpt  */
#line 367 "parser.y"
        {
            set_decl_line((yylsp[-2]).first_line);
            insert_symbol((yyvsp[-2].str), (yyvsp[-1].type), SYM_VAL, (yyvsp[-4].ival));
            (yyval.ast) = ast_new_node(NODE_VAR_DECL, (yylsp[-2]).first_line);
            (yyval.ast)->name = strdup((yyvsp[-2].str));
            (yyval.ast)->is_mutable = 0;
            (yyval.ast)->type_name = type_str((yyvsp[-1].type));
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 2188 "parser.tab.c"
    break;

  case 80: /* propertyDecl: modifiers KEYWORD_VAR IDENTIFIER typeAnnOpt initOpt  */
#line 377 "parser.y"
        {
            set_decl_line((yylsp[-2]).first_line);
            insert_symbol((yyvsp[-2].str), (yyvsp[-1].type), SYM_VAR, (yyvsp[-4].ival));
            (yyval.ast) = ast_new_node(NODE_VAR_DECL, (yylsp[-2]).first_line);
            (yyval.ast)->name = strdup((yyvsp[-2].str));
            (yyval.ast)->is_mutable = 1;
            (yyval.ast)->type_name = type_str((yyvsp[-1].type));
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 2202 "parser.tab.c"
    break;

  case 81: /* typeAnnOpt: %empty  */
#line 389 "parser.y"
                    { (yyval.type) = NULL; }
#line 2208 "parser.tab.c"
    break;

  case 82: /* typeAnnOpt: ':' type  */
#line 390 "parser.y"
                    { (yyval.type) = (yyvsp[0].type); }
#line 2214 "parser.tab.c"
    break;

  case 83: /* initOpt: %empty  */
#line 394 "parser.y"
                    { (yyval.ast) = NULL; }
#line 2220 "parser.tab.c"
    break;

  case 84: /* initOpt: '=' expr  */
#line 395 "parser.y"
                    { (yyval.ast) = (yyvsp[0].ast); }
#line 2226 "parser.tab.c"
    break;

  case 85: /* type: simpleType  */
#line 400 "parser.y"
                                            { (yyval.type) = (yyvsp[0].type); }
#line 2232 "parser.tab.c"
    break;

  case 86: /* type: simpleType '?'  */
#line 401 "parser.y"
                                            { (yyval.type) = create_nullable_type((yyvsp[-1].type)); }
#line 2238 "parser.tab.c"
    break;

  case 87: /* type: '(' typeListOpt ')' OP_ARROW type  */
#line 402 "parser.y"
                                            { (yyval.type) = create_function_type((yyvsp[-3].tlist), (yyvsp[0].type)); }
#line 2244 "parser.tab.c"
    break;

  case 88: /* simpleType: IDENTIFIER typeArgsOpt  */
#line 406 "parser.y"
                                            { (yyval.type) = create_base_type((yyvsp[-1].str), (yyvsp[0].tlist)); }
#line 2250 "parser.tab.c"
    break;

  case 89: /* simpleType: simpleType '.' IDENTIFIER typeArgsOpt  */
#line 407 "parser.y"
                                            { (yyval.type) = qualify_type((yyvsp[-3].type), (yyvsp[-1].str), (yyvsp[0].tlist)); }
#line 2256 "parser.tab.c"
    break;

  case 90: /* typeArgsOpt: %empty  */
#line 411 "parser.y"
                            { (yyval.tlist) = NULL; }
#line 2262 "parser.tab.c"
    break;

  case 91: /* typeArgsOpt: '<' typeList '>'  */
#line 412 "parser.y"
                            { (yyval.tlist) = (yyvsp[-1].tlist); }
#line 2268 "parser.tab.c"
    break;

  case 92: /* typeListOpt: %empty  */
#line 416 "parser.y"
                            { (yyval.tlist) = NULL; }
#line 2274 "parser.tab.c"
    break;

  case 93: /* typeListOpt: typeList  */
#line 417 "parser.y"
                            { (yyval.tlist) = (yyvsp[0].tlist); }
#line 2280 "parser.tab.c"
    break;

  case 94: /* typeList: type  */
#line 421 "parser.y"
                            { (yyval.tlist) = typelist_append(NULL, (yyvsp[0].type)); }
#line 2286 "parser.tab.c"
    break;

  case 95: /* typeList: typeList ',' type  */
#line 422 "parser.y"
                            { (yyval.tlist) = typelist_append((yyvsp[-2].tlist), (yyvsp[0].type)); }
#line 2292 "parser.tab.c"
    break;

  case 96: /* $@5: %empty  */
#line 427 "parser.y"
          { enter_scope(SCOPE_BLOCK, "block"); }
#line 2298 "parser.tab.c"
    break;

  case 97: /* block: '{' $@5 statements '}'  */
#line 428 "parser.y"
        {
            leave_scope();
            (yyval.ast) = ast_new_node(NODE_BLOCK, (yylsp[-3]).first_line);
            if ((yyvsp[-1].ast)) ast_add_child((yyval.ast), (yyvsp[-1].ast));
        }
#line 2308 "parser.tab.c"
    break;

  case 98: /* statements: %empty  */
#line 437 "parser.y"
        { (yyval.ast) = ast_new_node(NODE_STMT_LIST, 0); }
#line 2314 "parser.tab.c"
    break;

  case 99: /* statements: statements statement  */
#line 439 "parser.y"
        {
            (yyval.ast) = (yyvsp[-1].ast);
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 2323 "parser.tab.c"
    break;

  case 100: /* statement: propertyDecl semiOpt  */
#line 447 "parser.y"
        { (yyval.ast) = (yyvsp[-1].ast); }
#line 2329 "parser.tab.c"
    break;

  case 101: /* statement: funDecl semiOpt  */
#line 449 "parser.y"
        { (yyval.ast) = (yyvsp[-1].ast); }
#line 2335 "parser.tab.c"
    break;

  case 102: /* statement: iterationStatement  */
#line 451 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2341 "parser.tab.c"
    break;

  case 103: /* statement: KEYWORD_RETURN exprOpt semiOpt  */
#line 453 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_RETURN_STMT, (yylsp[-2]).first_line);
            if ((yyvsp[-1].ast)) ast_add_child((yyval.ast), (yyvsp[-1].ast));
        }
#line 2350 "parser.tab.c"
    break;

  case 104: /* statement: KEYWORD_BREAK semiOpt  */
#line 458 "parser.y"
        { (yyval.ast) = ast_new_node(NODE_BREAK_STMT, (yylsp[-1]).first_line); }
#line 2356 "parser.tab.c"
    break;

  case 105: /* statement: KEYWORD_CONTINUE semiOpt  */
#line 460 "parser.y"
        { (yyval.ast) = ast_new_node(NODE_CONTINUE_STMT, (yylsp[-1]).first_line); }
#line 2362 "parser.tab.c"
    break;

  case 106: /* statement: KEYWORD_THROW expr semiOpt  */
#line 462 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_THROW_STMT, (yylsp[-2]).first_line);
            if ((yyvsp[-1].ast)) ast_add_child((yyval.ast), (yyvsp[-1].ast));
        }
#line 2371 "parser.tab.c"
    break;

  case 107: /* statement: expr semiOpt  */
#line 467 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_EXPR_STMT, (yylsp[-1]).first_line);
            if ((yyvsp[-1].ast)) ast_add_child((yyval.ast), (yyvsp[-1].ast));
        }
#line 2380 "parser.tab.c"
    break;

  case 108: /* statement: ';'  */
#line 472 "parser.y"
        { (yyval.ast) = NULL; }
#line 2386 "parser.tab.c"
    break;

  case 109: /* exprOpt: %empty  */
#line 476 "parser.y"
                  { (yyval.ast) = NULL; }
#line 2392 "parser.tab.c"
    break;

  case 110: /* exprOpt: expr  */
#line 477 "parser.y"
                  { (yyval.ast) = (yyvsp[0].ast); }
#line 2398 "parser.tab.c"
    break;

  case 111: /* iterationStatement: KEYWORD_WHILE '(' expr ')' controlBody  */
#line 482 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_WHILE_STMT, (yylsp[-4]).first_line);
            if ((yyvsp[-2].ast)) ast_add_child((yyval.ast), (yyvsp[-2].ast));
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 2408 "parser.tab.c"
    break;

  case 112: /* iterationStatement: KEYWORD_DO controlBody KEYWORD_WHILE '(' expr ')' semiOpt  */
#line 488 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_DO_WHILE_STMT, (yylsp[-6]).first_line);
            if ((yyvsp[-5].ast)) ast_add_child((yyval.ast), (yyvsp[-5].ast));
            if ((yyvsp[-2].ast)) ast_add_child((yyval.ast), (yyvsp[-2].ast));
        }
#line 2418 "parser.tab.c"
    break;

  case 113: /* $@6: %empty  */
#line 494 "parser.y"
        {
            enter_scope(SCOPE_BLOCK, "for");
            set_decl_line((yylsp[-3]).first_line);
            insert_symbol((yyvsp[-3].str), NULL, SYM_VAL, 0);
        }
#line 2428 "parser.tab.c"
    break;

  case 114: /* iterationStatement: KEYWORD_FOR '(' IDENTIFIER KEYWORD_IN expr ')' $@6 controlBody  */
#line 500 "parser.y"
        {
            leave_scope();
            (yyval.ast) = ast_new_node(NODE_FOR_STMT, (yylsp[-7]).first_line);
            (yyval.ast)->name = strdup((yyvsp[-5].str));
            if ((yyvsp[-3].ast)) ast_add_child((yyval.ast), (yyvsp[-3].ast));
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 2440 "parser.tab.c"
    break;

  case 115: /* controlBody: block  */
#line 510 "parser.y"
                { (yyval.ast) = (yyvsp[0].ast); }
#line 2446 "parser.tab.c"
    break;

  case 116: /* controlBody: statement  */
#line 511 "parser.y"
                { (yyval.ast) = (yyvsp[0].ast); }
#line 2452 "parser.tab.c"
    break;

  case 117: /* expr: assignmentExpr  */
#line 516 "parser.y"
                     { (yyval.ast) = (yyvsp[0].ast); }
#line 2458 "parser.tab.c"
    break;

  case 118: /* assignmentExpr: logicalOrExpr  */
#line 521 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2464 "parser.tab.c"
    break;

  case 119: /* assignmentExpr: postfixExpr '=' assignmentExpr  */
#line 523 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_ASSIGN_STMT, (yylsp[-1]).first_line);
            (yyval.ast)->name = strdup("=");
            ast_add_child((yyval.ast), (yyvsp[-2].ast));
            ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 2475 "parser.tab.c"
    break;

  case 120: /* assignmentExpr: postfixExpr OP_ADD_ASSIGN assignmentExpr  */
#line 530 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_ASSIGN_STMT, (yylsp[-1]).first_line);
            (yyval.ast)->name = strdup("+=");
            ast_add_child((yyval.ast), (yyvsp[-2].ast));
            ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 2486 "parser.tab.c"
    break;

  case 121: /* assignmentExpr: postfixExpr OP_SUB_ASSIGN assignmentExpr  */
#line 537 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_ASSIGN_STMT, (yylsp[-1]).first_line);
            (yyval.ast)->name = strdup("-=");
            ast_add_child((yyval.ast), (yyvsp[-2].ast));
            ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 2497 "parser.tab.c"
    break;

  case 122: /* assignmentExpr: postfixExpr OP_MUL_ASSIGN assignmentExpr  */
#line 544 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_ASSIGN_STMT, (yylsp[-1]).first_line);
            (yyval.ast)->name = strdup("*=");
            ast_add_child((yyval.ast), (yyvsp[-2].ast));
            ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 2508 "parser.tab.c"
    break;

  case 123: /* assignmentExpr: postfixExpr OP_DIV_ASSIGN assignmentExpr  */
#line 551 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_ASSIGN_STMT, (yylsp[-1]).first_line);
            (yyval.ast)->name = strdup("/=");
            ast_add_child((yyval.ast), (yyvsp[-2].ast));
            ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 2519 "parser.tab.c"
    break;

  case 124: /* assignmentExpr: postfixExpr OP_MOD_ASSIGN assignmentExpr  */
#line 558 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_ASSIGN_STMT, (yylsp[-1]).first_line);
            (yyval.ast)->name = strdup("%=");
            ast_add_child((yyval.ast), (yyvsp[-2].ast));
            ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 2530 "parser.tab.c"
    break;

  case 125: /* logicalOrExpr: logicalAndExpr  */
#line 568 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2536 "parser.tab.c"
    break;

  case 126: /* logicalOrExpr: logicalOrExpr OP_OR logicalAndExpr  */
#line 570 "parser.y"
        { (yyval.ast) = ast_new_binary("||", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2542 "parser.tab.c"
    break;

  case 127: /* logicalAndExpr: equalityExpr  */
#line 575 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2548 "parser.tab.c"
    break;

  case 128: /* logicalAndExpr: logicalAndExpr OP_AND equalityExpr  */
#line 577 "parser.y"
        { (yyval.ast) = ast_new_binary("&&", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2554 "parser.tab.c"
    break;

  case 129: /* equalityExpr: relationalExpr  */
#line 582 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2560 "parser.tab.c"
    break;

  case 130: /* equalityExpr: equalityExpr OP_EQ relationalExpr  */
#line 584 "parser.y"
        { (yyval.ast) = ast_new_binary("==", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2566 "parser.tab.c"
    break;

  case 131: /* equalityExpr: equalityExpr OP_NOT_EQ relationalExpr  */
#line 586 "parser.y"
        { (yyval.ast) = ast_new_binary("!=", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2572 "parser.tab.c"
    break;

  case 132: /* relationalExpr: namedCheckExpr  */
#line 591 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2578 "parser.tab.c"
    break;

  case 133: /* relationalExpr: relationalExpr '<' namedCheckExpr  */
#line 593 "parser.y"
        { (yyval.ast) = ast_new_binary("<", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2584 "parser.tab.c"
    break;

  case 134: /* relationalExpr: relationalExpr '>' namedCheckExpr  */
#line 595 "parser.y"
        { (yyval.ast) = ast_new_binary(">", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2590 "parser.tab.c"
    break;

  case 135: /* relationalExpr: relationalExpr OP_LE namedCheckExpr  */
#line 597 "parser.y"
        { (yyval.ast) = ast_new_binary("<=", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2596 "parser.tab.c"
    break;

  case 136: /* relationalExpr: relationalExpr OP_GE namedCheckExpr  */
#line 599 "parser.y"
        { (yyval.ast) = ast_new_binary(">=", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2602 "parser.tab.c"
    break;

  case 137: /* namedCheckExpr: elvisExpr  */
#line 604 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2608 "parser.tab.c"
    break;

  case 138: /* namedCheckExpr: namedCheckExpr KEYWORD_IN elvisExpr  */
#line 606 "parser.y"
        { (yyval.ast) = ast_new_binary("in", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2614 "parser.tab.c"
    break;

  case 139: /* namedCheckExpr: namedCheckExpr KEYWORD_IS type  */
#line 608 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_BINARY_EXPR, (yylsp[-1]).first_line);
            (yyval.ast)->name = strdup("is");
            ast_add_child((yyval.ast), (yyvsp[-2].ast));
            { char *ts_ = type_str((yyvsp[0].type)); if (ts_) { ast_add_child((yyval.ast), ast_new_ident(ts_, (yylsp[0]).first_line)); free(ts_); } }
        }
#line 2625 "parser.tab.c"
    break;

  case 140: /* namedCheckExpr: namedCheckExpr KEYWORD_NOT_IS type  */
#line 615 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_BINARY_EXPR, (yylsp[-1]).first_line);
            (yyval.ast)->name = strdup("!is");
            ast_add_child((yyval.ast), (yyvsp[-2].ast));
            { char *ts_ = type_str((yyvsp[0].type)); if (ts_) { ast_add_child((yyval.ast), ast_new_ident(ts_, (yylsp[0]).first_line)); free(ts_); } }
        }
#line 2636 "parser.tab.c"
    break;

  case 141: /* elvisExpr: rangeExpr  */
#line 625 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2642 "parser.tab.c"
    break;

  case 142: /* elvisExpr: elvisExpr OP_ELVIS rangeExpr  */
#line 627 "parser.y"
        { (yyval.ast) = ast_new_binary("?:", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2648 "parser.tab.c"
    break;

  case 143: /* rangeExpr: additiveExpr  */
#line 632 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2654 "parser.tab.c"
    break;

  case 144: /* rangeExpr: rangeExpr OP_RANGE additiveExpr  */
#line 634 "parser.y"
        { (yyval.ast) = ast_new_binary("..", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2660 "parser.tab.c"
    break;

  case 145: /* additiveExpr: multiplicativeExpr  */
#line 639 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2666 "parser.tab.c"
    break;

  case 146: /* additiveExpr: additiveExpr '+' multiplicativeExpr  */
#line 641 "parser.y"
        { (yyval.ast) = ast_new_binary("+", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2672 "parser.tab.c"
    break;

  case 147: /* additiveExpr: additiveExpr '-' multiplicativeExpr  */
#line 643 "parser.y"
        { (yyval.ast) = ast_new_binary("-", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2678 "parser.tab.c"
    break;

  case 148: /* multiplicativeExpr: asExpr  */
#line 648 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2684 "parser.tab.c"
    break;

  case 149: /* multiplicativeExpr: multiplicativeExpr '*' asExpr  */
#line 650 "parser.y"
        { (yyval.ast) = ast_new_binary("*", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2690 "parser.tab.c"
    break;

  case 150: /* multiplicativeExpr: multiplicativeExpr '/' asExpr  */
#line 652 "parser.y"
        { (yyval.ast) = ast_new_binary("/", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2696 "parser.tab.c"
    break;

  case 151: /* multiplicativeExpr: multiplicativeExpr '%' asExpr  */
#line 654 "parser.y"
        { (yyval.ast) = ast_new_binary("%", (yyvsp[-2].ast), (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2702 "parser.tab.c"
    break;

  case 152: /* asExpr: unaryExpr  */
#line 659 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2708 "parser.tab.c"
    break;

  case 153: /* asExpr: asExpr KEYWORD_AS type  */
#line 661 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_BINARY_EXPR, (yylsp[-1]).first_line);
            (yyval.ast)->name = strdup("as");
            ast_add_child((yyval.ast), (yyvsp[-2].ast));
            { char *ts_ = type_str((yyvsp[0].type)); if (ts_) { ast_add_child((yyval.ast), ast_new_ident(ts_, (yylsp[0]).first_line)); free(ts_); } }
        }
#line 2719 "parser.tab.c"
    break;

  case 154: /* asExpr: asExpr OP_AS_SAFE type  */
#line 668 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_BINARY_EXPR, (yylsp[-1]).first_line);
            (yyval.ast)->name = strdup("as?");
            ast_add_child((yyval.ast), (yyvsp[-2].ast));
            { char *ts_ = type_str((yyvsp[0].type)); if (ts_) { ast_add_child((yyval.ast), ast_new_ident(ts_, (yylsp[0]).first_line)); free(ts_); } }
        }
#line 2730 "parser.tab.c"
    break;

  case 155: /* unaryExpr: postfixExpr  */
#line 678 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2736 "parser.tab.c"
    break;

  case 156: /* unaryExpr: '-' unaryExpr  */
#line 680 "parser.y"
        { (yyval.ast) = ast_new_unary("-", (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2742 "parser.tab.c"
    break;

  case 157: /* unaryExpr: '+' unaryExpr  */
#line 682 "parser.y"
        { (yyval.ast) = ast_new_unary("+", (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2748 "parser.tab.c"
    break;

  case 158: /* unaryExpr: '!' unaryExpr  */
#line 684 "parser.y"
        { (yyval.ast) = ast_new_unary("!", (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2754 "parser.tab.c"
    break;

  case 159: /* unaryExpr: OP_INCR unaryExpr  */
#line 686 "parser.y"
        { (yyval.ast) = ast_new_unary("++(pre)", (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2760 "parser.tab.c"
    break;

  case 160: /* unaryExpr: OP_DECR unaryExpr  */
#line 688 "parser.y"
        { (yyval.ast) = ast_new_unary("--(pre)", (yyvsp[0].ast), (yylsp[-1]).first_line); }
#line 2766 "parser.tab.c"
    break;

  case 161: /* postfixExpr: primary  */
#line 693 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2772 "parser.tab.c"
    break;

  case 162: /* postfixExpr: postfixExpr '.' IDENTIFIER  */
#line 695 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_MEMBER_EXPR, (yylsp[-1]).first_line);
            (yyval.ast)->name = strdup((yyvsp[0].str));
            ast_add_child((yyval.ast), (yyvsp[-2].ast));
        }
#line 2782 "parser.tab.c"
    break;

  case 163: /* postfixExpr: postfixExpr OP_SAFE_NAV IDENTIFIER  */
#line 701 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_MEMBER_EXPR, (yylsp[-1]).first_line);
            (yyval.ast)->name = strdup((yyvsp[0].str));
            (yyval.ast)->type_name = strdup("?.");
            ast_add_child((yyval.ast), (yyvsp[-2].ast));
        }
#line 2793 "parser.tab.c"
    break;

  case 164: /* postfixExpr: postfixExpr '(' argListOpt ')'  */
#line 708 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_CALL_EXPR, (yylsp[-2]).first_line);
            ast_add_child((yyval.ast), (yyvsp[-3].ast));
            if ((yyvsp[-1].ast)) ast_add_child((yyval.ast), (yyvsp[-1].ast));
        }
#line 2803 "parser.tab.c"
    break;

  case 165: /* postfixExpr: postfixExpr '[' expr ']'  */
#line 714 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_INDEX_EXPR, (yylsp[-2]).first_line);
            ast_add_child((yyval.ast), (yyvsp[-3].ast));
            if ((yyvsp[-1].ast)) ast_add_child((yyval.ast), (yyvsp[-1].ast));
        }
#line 2813 "parser.tab.c"
    break;

  case 166: /* postfixExpr: postfixExpr OP_INCR  */
#line 720 "parser.y"
        { (yyval.ast) = ast_new_unary("++(post)", (yyvsp[-1].ast), (yylsp[0]).first_line); }
#line 2819 "parser.tab.c"
    break;

  case 167: /* postfixExpr: postfixExpr OP_DECR  */
#line 722 "parser.y"
        { (yyval.ast) = ast_new_unary("--(post)", (yyvsp[-1].ast), (yylsp[0]).first_line); }
#line 2825 "parser.tab.c"
    break;

  case 168: /* primary: IDENTIFIER  */
#line 727 "parser.y"
        {
            if (!lookup_symbol((yyvsp[0].str))) record_reference((yyvsp[0].str));
            (yyval.ast) = ast_new_ident((yyvsp[0].str), (yylsp[0]).first_line);
        }
#line 2834 "parser.tab.c"
    break;

  case 169: /* primary: INT_CONST  */
#line 732 "parser.y"
        {
            (yyval.ast) = ast_new_int(strtoll((yyvsp[0].str), NULL, 10), (yylsp[0]).first_line);
            if (strpbrk((yyvsp[0].str), "lL")) (yyval.ast)->type_name = strdup("Long");
        }
#line 2843 "parser.tab.c"
    break;

  case 170: /* primary: FLOAT_CONST  */
#line 737 "parser.y"
        {
            (yyval.ast) = ast_new_float(strtod((yyvsp[0].str), NULL), (yylsp[0]).first_line);
            size_t fl_ = strlen((yyvsp[0].str));
            if (fl_ && ((yyvsp[0].str)[fl_ - 1] == 'f' || (yyvsp[0].str)[fl_ - 1] == 'F')) (yyval.ast)->type_name = strdup("Float");
        }
#line 2853 "parser.tab.c"
    break;

  case 171: /* primary: CHAR_CONST  */
#line 743 "parser.y"
        {
            (yyval.ast) = ast_new_string((yyvsp[0].str), (yylsp[0]).first_line);
            (yyval.ast)->type_name = strdup("Char");          /* a string node marked as Char */
        }
#line 2862 "parser.tab.c"
    break;

  case 172: /* primary: STRING_LITERAL  */
#line 748 "parser.y"
        { (yyval.ast) = ast_new_string((yyvsp[0].str), (yylsp[0]).first_line); }
#line 2868 "parser.tab.c"
    break;

  case 173: /* primary: BOOL_CONST  */
#line 750 "parser.y"
        { (yyval.ast) = ast_new_bool((yyvsp[0].str) && ((yyvsp[0].str)[0] == 't' || (yyvsp[0].str)[0] == 'T' || (yyvsp[0].str)[0] == '1'), (yylsp[0]).first_line); }
#line 2874 "parser.tab.c"
    break;

  case 174: /* primary: NULL_CONST  */
#line 752 "parser.y"
        { (yyval.ast) = ast_new_null((yylsp[0]).first_line); }
#line 2880 "parser.tab.c"
    break;

  case 175: /* primary: KEYWORD_THIS  */
#line 754 "parser.y"
        { (yyval.ast) = ast_new_ident("this", (yylsp[0]).first_line); }
#line 2886 "parser.tab.c"
    break;

  case 176: /* primary: '(' expr ')'  */
#line 756 "parser.y"
        { (yyval.ast) = (yyvsp[-1].ast); }
#line 2892 "parser.tab.c"
    break;

  case 177: /* primary: whenExpr  */
#line 758 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2898 "parser.tab.c"
    break;

  case 178: /* primary: tryExpr  */
#line 760 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2904 "parser.tab.c"
    break;

  case 179: /* primary: ifExpr  */
#line 762 "parser.y"
        { (yyval.ast) = (yyvsp[0].ast); }
#line 2910 "parser.tab.c"
    break;

  case 180: /* argListOpt: %empty  */
#line 766 "parser.y"
                  { (yyval.ast) = NULL; }
#line 2916 "parser.tab.c"
    break;

  case 181: /* argListOpt: argList  */
#line 767 "parser.y"
                  { (yyval.ast) = (yyvsp[0].ast); }
#line 2922 "parser.tab.c"
    break;

  case 182: /* argList: expr  */
#line 772 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_ARG_LIST, 0);
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 2931 "parser.tab.c"
    break;

  case 183: /* argList: argList ',' expr  */
#line 777 "parser.y"
        {
            (yyval.ast) = (yyvsp[-2].ast);
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 2940 "parser.tab.c"
    break;

  case 184: /* ifExpr: KEYWORD_IF '(' expr ')' controlBody  */
#line 786 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_IF_STMT, (yylsp[-4]).first_line);
            (yyval.ast)->name = strdup("if");
            if ((yyvsp[-2].ast)) ast_add_child((yyval.ast), (yyvsp[-2].ast));
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 2951 "parser.tab.c"
    break;

  case 185: /* ifExpr: KEYWORD_IF '(' expr ')' controlBody KEYWORD_ELSE controlBody  */
#line 793 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_IF_STMT, (yylsp[-6]).first_line);
            (yyval.ast)->name = strdup("if");
            if ((yyvsp[-4].ast)) ast_add_child((yyval.ast), (yyvsp[-4].ast));
            if ((yyvsp[-2].ast)) ast_add_child((yyval.ast), (yyvsp[-2].ast));
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 2963 "parser.tab.c"
    break;

  case 186: /* whenExpr: KEYWORD_WHEN whenSubjectOpt '{' whenEntries '}'  */
#line 805 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_IF_STMT, (yylsp[-4]).first_line);
            (yyval.ast)->name = strdup("when");
            if ((yyvsp[-3].ast)) ast_add_child((yyval.ast), (yyvsp[-3].ast));
            if ((yyvsp[-1].ast)) ast_add_child((yyval.ast), (yyvsp[-1].ast));
        }
#line 2974 "parser.tab.c"
    break;

  case 187: /* whenSubjectOpt: %empty  */
#line 814 "parser.y"
                  { (yyval.ast) = NULL; }
#line 2980 "parser.tab.c"
    break;

  case 188: /* whenSubjectOpt: '(' expr ')'  */
#line 815 "parser.y"
                   { (yyval.ast) = (yyvsp[-1].ast); }
#line 2986 "parser.tab.c"
    break;

  case 189: /* whenEntries: %empty  */
#line 820 "parser.y"
        { (yyval.ast) = ast_new_node(NODE_STMT_LIST, 0); }
#line 2992 "parser.tab.c"
    break;

  case 190: /* whenEntries: whenEntries whenEntry  */
#line 822 "parser.y"
        {
            (yyval.ast) = (yyvsp[-1].ast);
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 3001 "parser.tab.c"
    break;

  case 191: /* whenEntry: whenCondList OP_ARROW controlBody semiOpt  */
#line 830 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_BLOCK, (yylsp[-2]).first_line);
            if ((yyvsp[-3].ast)) ast_add_child((yyval.ast), (yyvsp[-3].ast));
            if ((yyvsp[-1].ast)) ast_add_child((yyval.ast), (yyvsp[-1].ast));
        }
#line 3011 "parser.tab.c"
    break;

  case 192: /* whenEntry: KEYWORD_ELSE OP_ARROW controlBody semiOpt  */
#line 836 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_BLOCK, (yylsp[-3]).first_line);
            (yyval.ast)->name = strdup("else");
            if ((yyvsp[-1].ast)) ast_add_child((yyval.ast), (yyvsp[-1].ast));
        }
#line 3021 "parser.tab.c"
    break;

  case 193: /* whenCondList: whenCond  */
#line 845 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_ARG_LIST, 0);
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 3030 "parser.tab.c"
    break;

  case 194: /* whenCondList: whenCondList ',' whenCond  */
#line 850 "parser.y"
        {
            (yyval.ast) = (yyvsp[-2].ast);
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 3039 "parser.tab.c"
    break;

  case 195: /* whenCond: expr  */
#line 857 "parser.y"
           { (yyval.ast) = (yyvsp[0].ast); }
#line 3045 "parser.tab.c"
    break;

  case 196: /* tryExpr: KEYWORD_TRY block catchList  */
#line 863 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_TRY_STMT, (yylsp[-2]).first_line);
            if ((yyvsp[-1].ast)) ast_add_child((yyval.ast), (yyvsp[-1].ast));
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 3055 "parser.tab.c"
    break;

  case 197: /* tryExpr: KEYWORD_TRY block finallyBlock  */
#line 869 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_TRY_STMT, (yylsp[-2]).first_line);
            if ((yyvsp[-1].ast)) ast_add_child((yyval.ast), (yyvsp[-1].ast));
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 3065 "parser.tab.c"
    break;

  case 198: /* tryExpr: KEYWORD_TRY block catchList finallyBlock  */
#line 875 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_TRY_STMT, (yylsp[-3]).first_line);
            if ((yyvsp[-2].ast)) ast_add_child((yyval.ast), (yyvsp[-2].ast));
            if ((yyvsp[-1].ast)) ast_add_child((yyval.ast), (yyvsp[-1].ast));
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 3076 "parser.tab.c"
    break;

  case 199: /* finallyBlock: KEYWORD_FINALLY block  */
#line 885 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_BLOCK, (yylsp[-1]).first_line);
            (yyval.ast)->name = strdup("finally");
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 3086 "parser.tab.c"
    break;

  case 200: /* catchList: catchClause  */
#line 894 "parser.y"
        {
            (yyval.ast) = ast_new_node(NODE_STMT_LIST, 0);
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 3095 "parser.tab.c"
    break;

  case 201: /* catchList: catchList catchClause  */
#line 899 "parser.y"
        {
            (yyval.ast) = (yyvsp[-1].ast);
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 3104 "parser.tab.c"
    break;

  case 202: /* $@7: %empty  */
#line 907 "parser.y"
        {
            enter_scope(SCOPE_BLOCK, "catch");
            set_decl_line((yylsp[-3]).first_line);
            insert_symbol((yyvsp[-3].str), (yyvsp[-1].type), SYM_PARAM, 0);
        }
#line 3114 "parser.tab.c"
    break;

  case 203: /* catchClause: KEYWORD_CATCH '(' IDENTIFIER ':' type ')' $@7 block  */
#line 913 "parser.y"
        {
            leave_scope();
            (yyval.ast) = ast_new_node(NODE_CATCH_CLAUSE, (yylsp[-5]).first_line);
            (yyval.ast)->name = strdup((yyvsp[-5].str));
            (yyval.ast)->type_name = type_str((yyvsp[-3].type));
            if ((yyvsp[0].ast)) ast_add_child((yyval.ast), (yyvsp[0].ast));
        }
#line 3126 "parser.tab.c"
    break;


#line 3130 "parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  yyerror_range[1] = yylloc;
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, &yylloc);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 922 "parser.y"


void yyerror(const char *s) {
    fprintf(stderr, "Parse error on line %d near '%s': %s\n", line_count, yytext, s);
}
