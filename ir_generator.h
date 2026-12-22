#ifndef IR_GENERATOR_H
#define IR_GENERATOR_H

#include "ast.h"          /* ASTNode الخاص بمشروع Kotlin */
#include "symbol_table.h"

/* --- Intermediate Representation (3-Address Code) for Kotlin --- */

typedef enum {
    /* arithmetic / comparison */
    IR_ADD, IR_SUB, IR_MUL, IR_DIV, IR_MOD,
    IR_EQ, IR_NE, IR_LT, IR_GT, IR_LE, IR_GE,
    /* Kotlin specific (&& || ?: are lowered to jumps, so no opcode for them) */
    IR_RANGE, IR_IN, IR_NOT_IN, IR_IS, IR_NOT_IS, IR_AS, IR_AS_SAFE,
    IR_NOT_NULL,                 /* x!!  */
    IR_UNARY_MINUS, IR_UNARY_PLUS, IR_NOT,
    IR_ASSIGN,
    /* control flow */
    IR_GOTO, IR_IF_FALSE_GOTO, IR_IF_TRUE_GOTO,
    IR_LABEL,
    /* objects / arrays */
    IR_ALLOC_OBJ,
    IR_MEMBER_LOAD, IR_MEMBER_STORE,
    IR_INDEX_LOAD, IR_INDEX_STORE,
    /* calls */
    IR_CALL, IR_PARAM, IR_RETURN,
    IR_THROW,
    IR_PRINT,                    /* PRINT v  (println / print) */
    IR_NOP,
    IR_HALT
} OpCode;

typedef enum {
    OP_NONE,
    OP_INT_CONST,
    OP_FLOAT_CONST,
    OP_STRING_LITERAL,
    OP_BOOL_CONST,
    OP_NULL_CONST,
    OP_IDENTIFIER,
    OP_TEMPORARY,
    OP_LABEL,
    OP_TYPE                      /* اسم type (لـ is / as) */
} OperandType;

/* ملاحظة: كل النصوص (name) مملوكة لـ string pool داخلي ويتم تحريرها مرة واحدة
   في free_ir_lists()، لذلك نسخ Operand بالقيمة آمن (ما فيه double free). */
typedef struct {
    OperandType type;
    union {
        long long int_val;
        double    float_val;
        char     *name;         /* identifier / temp / label / string / type */
    } val;
} Operand;

typedef struct Instruction {
    OpCode opcode;
    Operand result;
    Operand arg1;
    Operand arg2;
    struct Instruction *next;
} Instruction;

/* --- Global IR lists (heads only; tails are internal) --- */
extern Instruction *global_declarations_head;
extern Instruction *main_ir_head;
extern Instruction *other_funcs_ir_head;

/* --- API --- */
Operand      Generate_IR(ASTNode *node);
Instruction *optimize_ir(Instruction *head);   /* peephole آمن، يرجع head الجديد */
void         optimize_all_ir(void);            /* يطبق optimize_ir على القوائم الثلاث */
void         print_ir_to_file(const char *filename);
void         print_ir_to_stdout(void);
void         free_ir_lists(void);

#endif /* IR_GENERATOR_H */