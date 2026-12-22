/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_PARSER_TAB_H_INCLUDED
# define YY_YY_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif
/* "%code requires" blocks.  */
#line 3 "parser.y"

    #include "ast.h"
    #include "symbol_table.h"

#line 54 "parser.tab.h"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    IDENTIFIER = 258,              /* IDENTIFIER  */
    INT_CONST = 259,               /* INT_CONST  */
    FLOAT_CONST = 260,             /* FLOAT_CONST  */
    CHAR_CONST = 261,              /* CHAR_CONST  */
    STRING_LITERAL = 262,          /* STRING_LITERAL  */
    BOOL_CONST = 263,              /* BOOL_CONST  */
    KEYWORD_IMPORT = 264,          /* KEYWORD_IMPORT  */
    KEYWORD_CLASS = 265,           /* KEYWORD_CLASS  */
    KEYWORD_INTERFACE = 266,       /* KEYWORD_INTERFACE  */
    KEYWORD_OBJECT = 267,          /* KEYWORD_OBJECT  */
    KEYWORD_FUN = 268,             /* KEYWORD_FUN  */
    KEYWORD_VAL = 269,             /* KEYWORD_VAL  */
    KEYWORD_VAR = 270,             /* KEYWORD_VAR  */
    KEYWORD_IF = 271,              /* KEYWORD_IF  */
    KEYWORD_ELSE = 272,            /* KEYWORD_ELSE  */
    KEYWORD_WHEN = 273,            /* KEYWORD_WHEN  */
    KEYWORD_FOR = 274,             /* KEYWORD_FOR  */
    KEYWORD_WHILE = 275,           /* KEYWORD_WHILE  */
    KEYWORD_DO = 276,              /* KEYWORD_DO  */
    KEYWORD_RETURN = 277,          /* KEYWORD_RETURN  */
    KEYWORD_BREAK = 278,           /* KEYWORD_BREAK  */
    KEYWORD_CONTINUE = 279,        /* KEYWORD_CONTINUE  */
    KEYWORD_TRY = 280,             /* KEYWORD_TRY  */
    KEYWORD_CATCH = 281,           /* KEYWORD_CATCH  */
    KEYWORD_FINALLY = 282,         /* KEYWORD_FINALLY  */
    KEYWORD_THROW = 283,           /* KEYWORD_THROW  */
    KEYWORD_THIS = 284,            /* KEYWORD_THIS  */
    KEYWORD_PACKAGE = 285,         /* KEYWORD_PACKAGE  */
    KEYWORD_IS = 286,              /* KEYWORD_IS  */
    KEYWORD_NOT_IS = 287,          /* KEYWORD_NOT_IS  */
    KEYWORD_AS = 288,              /* KEYWORD_AS  */
    OP_AS_SAFE = 289,              /* OP_AS_SAFE  */
    NULL_CONST = 290,              /* NULL_CONST  */
    KEYWORD_IN = 291,              /* KEYWORD_IN  */
    MOD_PUBLIC = 292,              /* MOD_PUBLIC  */
    MOD_PRIVATE = 293,             /* MOD_PRIVATE  */
    MOD_PROTECTED = 294,           /* MOD_PROTECTED  */
    MOD_INTERNAL = 295,            /* MOD_INTERNAL  */
    MOD_ABSTRACT = 296,            /* MOD_ABSTRACT  */
    MOD_FINAL = 297,               /* MOD_FINAL  */
    MOD_OPEN = 298,                /* MOD_OPEN  */
    MOD_OVERRIDE = 299,            /* MOD_OVERRIDE  */
    MOD_CONST = 300,               /* MOD_CONST  */
    MOD_LATEINIT = 301,            /* MOD_LATEINIT  */
    MOD_ENUM = 302,                /* MOD_ENUM  */
    MOD_SEALED = 303,              /* MOD_SEALED  */
    MOD_DATA = 304,                /* MOD_DATA  */
    MOD_INNER = 305,               /* MOD_INNER  */
    MOD_INLINE = 306,              /* MOD_INLINE  */
    MOD_SUSPEND = 307,             /* MOD_SUSPEND  */
    MOD_OPERATOR = 308,            /* MOD_OPERATOR  */
    MOD_VARARG = 309,              /* MOD_VARARG  */
    MOD_ANNOTATION = 310,          /* MOD_ANNOTATION  */
    MOD_INFIX = 311,               /* MOD_INFIX  */
    OP_EQ = 312,                   /* OP_EQ  */
    OP_NOT_EQ = 313,               /* OP_NOT_EQ  */
    OP_LE = 314,                   /* OP_LE  */
    OP_GE = 315,                   /* OP_GE  */
    OP_AND = 316,                  /* OP_AND  */
    OP_OR = 317,                   /* OP_OR  */
    OP_ARROW = 318,                /* OP_ARROW  */
    OP_SAFE_NAV = 319,             /* OP_SAFE_NAV  */
    OP_ELVIS = 320,                /* OP_ELVIS  */
    OP_RANGE = 321,                /* OP_RANGE  */
    OP_ADD_ASSIGN = 322,           /* OP_ADD_ASSIGN  */
    OP_SUB_ASSIGN = 323,           /* OP_SUB_ASSIGN  */
    OP_MUL_ASSIGN = 324,           /* OP_MUL_ASSIGN  */
    OP_DIV_ASSIGN = 325,           /* OP_DIV_ASSIGN  */
    OP_MOD_ASSIGN = 326,           /* OP_MOD_ASSIGN  */
    OP_INCR = 327,                 /* OP_INCR  */
    OP_DECR = 328,                 /* OP_DECR  */
    UMINUS = 329,                  /* UMINUS  */
    PREFIX = 330,                  /* PREFIX  */
    POSTFIX = 331,                 /* POSTFIX  */
    LOWER_THAN_ELSE = 332          /* LOWER_THAN_ELSE  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 50 "parser.y"

    char     *str;
    int       ival;      /* modifier bitmask / val-var flag / funBody flag */
    Type     *type;
    TypeList *tlist;
    Symbol   *sym;
    ASTNode  *ast;

#line 157 "parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif

/* Location type.  */
#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE YYLTYPE;
struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
};
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif


extern YYSTYPE yylval;
extern YYLTYPE yylloc;

int yyparse (void);


#endif /* !YY_YY_PARSER_TAB_H_INCLUDED  */
