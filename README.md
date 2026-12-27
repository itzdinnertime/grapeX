# compiler

A small expression language, built in stages:

```
source -> [lexer] -> tokens -> [parser] -> AST -> [evaluator] -> value
                                             :
                     [semantic checks] -> [LLVM IR] -> [optimization pass]
```

Milestone 1 ends at the evaluator: `2 + 3 * (4 - 1)` -> `11`.

## Build

Requires a C++20 compiler, CMake >= 3.20 and (optionally) Ninja.
GoogleTest is fetched automatically at configure time.

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
./build/src/compiler
```

Drop `-G Ninja` to use the default Makefile generator.
