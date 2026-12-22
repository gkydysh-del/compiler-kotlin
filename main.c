/* ======================================================================
 *  main.c : driver of the Kotlin compiler
 *  lexer -> parser (+ symbol table) -> semantic analysis -> 3AC -> <source name>.3AC
 * ====================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>             /* strrchr */

#include "ast.h"
#include "symbol_table.h"
#include "semantics.h"
#include "ir_generator.h"

/* from parser.y / lexer.l */
extern int   yyparse(void);
extern FILE *yyin;
void print_identifier_table(void);      /* lexer: unique identifiers */

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <sourcefile.kt>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Cannot open input file");
        return 1;
    }

    /* test.kt -> test.3AC (holds the 3AC only, so the interpreter can load it) */
    char output_file[4096];
    char *dot = strrchr(argv[1], '.');          /* last dot = extension */
    char *slash = strrchr(argv[1], '/');
    int len = (dot && (!slash || dot > slash)) ? (int)(dot - argv[1])
                                               : (int)strlen(argv[1]);
    snprintf(output_file, sizeof output_file, "%.*s.3AC", len, argv[1]);
    remove(output_file);                        /* no stale result if this run fails */

    init_symbol_table();
    yyin = file;
    int result = yyparse();
    fclose(file);

    if (result == 0) {
        printf("Parsing completed successfully.\n");
    } else {
        printf("Parsing failed.\n");
    }

    resolve_pending_references();   /* forward references, unresolved names */
    if (result == 0 && ast_root)
        check_semantics(ast_root);  /* type checking (also fills inferred types) */

    print_identifier_table();       /* lexer: unique identifiers            */
    print_symbol_table();           /* parser: scoped symbol table          */

    if (result == 0 && ast_root) {
        printf("Semantic errors: %d, warnings: %d\n", semantic_errors, semantic_warnings);

        printf("\n================ Abstract Syntax Tree ================\n");
        ast_print(ast_root, 0);

        Generate_IR(ast_root);
        optimize_all_ir();
        print_ir_to_stdout();
        print_ir_to_file(output_file);
        free_ir_lists();
    } else {
        printf("Semantic errors: %d, warnings: %d\n", semantic_errors, semantic_warnings);
    }

    ast_free(ast_root);
    return result;
}