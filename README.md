Fast Lang Compiler (Oman CC Project)
=====================================

**Project**: A small compiler front-end for a language called "fast_lang" using Flex (lexer) and Bison (parser), generating three-address code (TAC).

**Requirements**
- GNU Bison
- GNU Flex
- g++ (MinGW-w64 or other GCC toolchain) or compatible C++ compiler

**Quick Build**
1. Generate parser and lexer:

```
bison -d fast_lang.y -o fast_lang.tab.c
flex -o lex.yy.c fast_lang.l
```

2. Compile everything into an executable (example using g++):

```
g++ main.cpp lex.yy.c fast_lang.tab.c -o fast_compiler
```

On Windows you may use MinGW or WSL; adjust commands accordingly.

**Run**

Feed an input source file to the compiler and capture TAC output:

```
./fast_compiler < input.txt > output.tac
```

Or run interactively (if `main.cpp` supports it):

```
fast_compiler
```

**Files (overview)**
- [fast_lang.y](fast_lang.y): Bison grammar and semantic actions. This defines the language syntax and is responsible for building AST nodes and/or emitting TAC via actions.
- [fast_lang.tab.c](fast_lang.tab.c): Generated parser implementation (produced by Bison).
- [fast_lang.tab.h](fast_lang.tab.h): Generated parser header with token definitions.
- [fast_lang.l](fast_lang.l): Flex lexer specification. Tokenizes input and provides tokens to the parser.
- [lex.yy.c](lex.yy.c): Generated lexer implementation (produced by Flex).
- [ast.h](ast.h): AST node definitions and helper declarations used by semantic actions in the parser and by the code generator.
- [main.cpp](main.cpp): Compiler driver. Typically initializes parser/lexer, drives parsing, and writes the generated TAC to files like `output.tac` or `input.txt.tac`.
- [input.txt](input.txt): Example input program used for testing.
- [input.txt.tac](input.txt.tac): Example TAC output produced from `input.txt`.
- [output.tac](output.tac): Another TAC output file produced by the compiler.
- [cases.txt](cases.txt): Additional test cases or sample programs.

**How it works (high level)**
- The lexer (`fast_lang.l`) converts source text into tokens.
- The parser (`fast_lang.y`) applies grammar rules and semantic actions to build AST nodes (defined in `ast.h`) and/or directly emit TAC.
- `main.cpp` ties everything together: it calls the parser, triggers semantic processing, and writes TAC to `output.tac`.

**Regenerating generated files**
If you edit the grammar or lexer, regenerate the parser/lexer and recompile:

```
# regenerate
bison -d fast_lang.y -o fast_lang.tab.c
flex -o lex.yy.c fast_lang.l

# recompile
g++ main.cpp lex.yy.c fast_lang.tab.c -o fast_compiler
```

**Testing**
- Use the provided `input.txt` or `cases.txt` as test inputs.
- Compare produced TAC (`output.tac` or `input.txt.tac`) against expected results.

**Tips & Notes**
- If `fast_lang.tab.c` and `lex.yy.c` are already in the repo, you can compile directly without running Flex/Bison.
- On Windows, installing Bison/Flex via MSYS2 or using WSL is recommended for smooth tooling compatibility.
- If compilation fails due to missing headers or linkage, ensure your compiler can find the C headers and link libraries produced by Flex/Bison.

**Next steps you might want**
- Add a `Makefile` or `build.bat` to automate the regenerate+compile steps.
- Add more sample programs in `cases.txt` and expected TAC outputs for regression tests.

---
Generated README for the repository. Adjust commands for your environment as needed.
