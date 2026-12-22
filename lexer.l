%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"
// Define token names for printing
int line_count = 1;
int comment_start_line = 0;

char string_buffer[4096];
char *string_buffer_ptr;

// Symbol table implementation (simple linked list)
typedef struct IdEntry {
    char *name;
    struct IdEntry *next;
} IdEntry;

IdEntry *identifier_list_head = NULL;

void add_to_symbol_table(const char *name);
void print_identifier_table(void);

// Updated to print line numbers
void print_token(int line, const char *token_type, const char *text) {
    printf("L%-4d %-25s : %s\n", line, token_type, text);
}

void print_error(int line, const char *error_type, const char *text) {
    fprintf(stderr, "Error on line %d: %s %s\n", line, error_type, text);
}

int yywrap(void);

/* give every token its line number (used by bison @N.first_line) */
#define YY_USER_ACTION  yylloc.first_line = yylloc.last_line = line_count;
%}

%option noinput nounput

%x IN_COMMENT
%x IN_STRING

/*Define regex for identifier */
ID      [a-zA-Z_][a-zA-Z0-9_]*

/* Integer constants (decimal, octal, hex) */
INT_CONST       0[xX][0-9a-fA-F]+|0[0-7]*|[1-9][0-9]*

/* Floating constants (simplified)*/
FLOAT_CONST   ([0-9]+\.[0-9]+([eE][+-]?[0-9]+)?)|([0-9]+[eE][+-]?[0-9]+)

/* Character constants (simple)*/
CHAR_CONST   \'([^\'\\\n]|\\.)\'

%%
"/*"         { comment_start_line = line_count; BEGIN(IN_COMMENT); }
<IN_COMMENT>{
"*/"       { BEGIN(INITIAL); }
\n         { line_count++; }
.          { /* Eat up comment characters */ }
<<EOF>>    { print_error(comment_start_line, "Unterminated multi-line comment starting on line", ""); exit(1); }
}

\"           { 
    string_buffer_ptr = string_buffer; 
    *string_buffer_ptr++ = '"'; /* Add opening quote */
    *string_buffer_ptr = '\0'; 
    BEGIN(IN_STRING); 
}
<IN_STRING>{
\"           { *string_buffer_ptr++ = '"'; /* Add closing quote */ *string_buffer_ptr = '\0'; print_token(line_count, "STRING_LITERAL", string_buffer); BEGIN(INITIAL);
               yylval.str = strdup(string_buffer);
               return STRING_LITERAL; }
([^\\\"\n]+) { strcpy(string_buffer_ptr, yytext); string_buffer_ptr += yyleng; }
(\\\")      { strcpy(string_buffer_ptr, yytext); string_buffer_ptr += yyleng; }
(\\[^\"])   { strcpy(string_buffer_ptr, yytext); string_buffer_ptr += yyleng; }
\n          { print_error(line_count, "Unterminated string literal", ""); line_count++; BEGIN(INITIAL); }
<<EOF>>     { print_error(line_count, "Unterminated string literal at end of file", ""); exit(1); }
}
\n                   { line_count++; } // Increment line counter
[ \t\r]+             ;   // skip other whitespace
"//".*               { /* skip single line comment, but it might contain a \n at the end, which the next rule will catch */ }
"#".*                { /* skip preprocessor directives */ }  
"import"             { return KEYWORD_IMPORT; }
"class"              { return KEYWORD_CLASS; }
"interface"          { return KEYWORD_INTERFACE; }
"object"             { return KEYWORD_OBJECT; }
"fun"                { return KEYWORD_FUN; }
"val"                { return KEYWORD_VAL; }
"var"                { return KEYWORD_VAR; }
"if"                 { return KEYWORD_IF; }
"else"               { return KEYWORD_ELSE; }
"when"               { return KEYWORD_WHEN; }
"for"                { return KEYWORD_FOR; }
"while"              { return KEYWORD_WHILE; }
"return"             { return KEYWORD_RETURN; }
"break"              { return KEYWORD_BREAK; }
"try"                { return KEYWORD_TRY; }
"catch"              { return KEYWORD_CATCH; }
"this"               { return KEYWORD_THIS; }
"null"               { return NULL_CONST; }
"true"|"false"       { return BOOL_CONST; }
"in"                 { return KEYWORD_IN; }
"package"            { return KEYWORD_PACKAGE; }
"do"                 { return KEYWORD_DO; }
"continue"           { return KEYWORD_CONTINUE; }
"throw"              { return KEYWORD_THROW; }
"finally"            { return KEYWORD_FINALLY; }
"is"                 { return KEYWORD_IS; }
"!is"                { return KEYWORD_NOT_IS; }
"as"                 { return KEYWORD_AS; }
"as?"                { return OP_AS_SAFE; }
"public"             { return MOD_PUBLIC; }
"private"            { return MOD_PRIVATE; }
"protected"          { return MOD_PROTECTED; }
"internal"           { return MOD_INTERNAL; }
"abstract"           { return MOD_ABSTRACT; }
"final"              { return MOD_FINAL; }
"open"               { return MOD_OPEN; }
"override"           { return MOD_OVERRIDE; }
"const"              { return MOD_CONST; }
"lateinit"           { return MOD_LATEINIT; }
"enum"               { return MOD_ENUM; }
"sealed"             { return MOD_SEALED; }
"data"               { return MOD_DATA; }
"inner"              { return MOD_INNER; }
"inline"             { return MOD_INLINE; }
"suspend"            { return MOD_SUSPEND; }
"operator"           { return MOD_OPERATOR; }
"vararg"             { return MOD_VARARG; }
"annotation"         { return MOD_ANNOTATION; }
"infix"              { return MOD_INFIX; }

{ID}                 {
                        add_to_symbol_table(yytext);
                        yylval.str = strdup(yytext);
                        return IDENTIFIER;
                     }

{INT_CONST}          { yylval.str = strdup(yytext); return INT_CONST; }
{FLOAT_CONST}        { yylval.str = strdup(yytext); return FLOAT_CONST; }
{CHAR_CONST}         { yylval.str = strdup(yytext); return CHAR_CONST; }

"=="                 { return OP_EQ; }
"!="                 { return OP_NOT_EQ; }
"<="                 { return OP_LE; }
">="                 { return OP_GE; }
"&&"                 { return OP_AND; }
"||"                 { return OP_OR; }
"->"                 { return OP_ARROW; }
"?."                 { return OP_SAFE_NAV; }
"?:"                 { return OP_ELVIS; }
".."                 { return OP_RANGE; }
"+="                 { return OP_ADD_ASSIGN; }
"-="                 { return OP_SUB_ASSIGN; }
"*="                 { return OP_MUL_ASSIGN; }
"/="                 { return OP_DIV_ASSIGN; }
"%="                 { return OP_MOD_ASSIGN; }
"++"                 { return OP_INCR; }
"--"                 { return OP_DECR; }

[+*/%=\-<>!(){}\[\];,.?:] { return yytext[0]; }
%%

void add_to_symbol_table(const char *name) {
    IdEntry *current = identifier_list_head;

    // Check if the symbol already exists to avoid duplicates
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return; // Already in the table
        }
        current = current->next;
    }

    // If not found, create a new symbol and add it to the head of the list
    IdEntry *new_symbol = (IdEntry *)malloc(sizeof(IdEntry));
    if (!new_symbol) {
        perror("Failed to allocate memory for symbol");
        exit(1);
    }
    new_symbol->name = strdup(name); // Use strdup to safely copy the identifier
    new_symbol->next = identifier_list_head;
    identifier_list_head = new_symbol;
}

void print_identifier_table(void) {
    printf("\n--- Unique Identifiers (lexer) ---\n");
    IdEntry *current = identifier_list_head;
    while (current != NULL) {
        printf("  %s\n", current->name);
        current = current->next;
    }
    printf("-----------------------------------------\n");
}

int yywrap(void) {
    return 1; // Signal that there are no more files to process
}
