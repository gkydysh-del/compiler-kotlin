# Kotlin Compiler

A compiler for a subset of the Kotlin language, written in C using Flex and Bison.

## Components

| File | Role |
|------|------|
| `lexer.l` | Lexical analysis (Flex) |
| `parser.y` | Syntax analysis (Bison) |
| `ast.c` / `ast.h` | Abstract Syntax Tree (AST) |
| `symbol_table.c` / `symbol_table.h` | Symbol table |
| `semantics.c` / `semantics.h` | Semantic analysis |
| `ir_generator.c` / `ir_generator.h` | Intermediate code generation |
| `3ACInterpreter/` | Three-address code (3AC) interpreter |
| `HelloWorld.kt` | Sample input program |
| `HelloWorld.3AC` | Three-address code for the sample |

## Requirements

- GCC
- Flex and Bison
- Make

## Build

```bash
make
```

## Authors

- Ghaidaa
- Suroor
- Dania
