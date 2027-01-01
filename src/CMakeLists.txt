# compiler_core: everything except main(). Lexer, parser and evaluator
# sources get added here as they are written.
add_library(compiler_core
  lexer/lexer.cpp
  parser/parser.cpp
)
target_include_directories(compiler_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(compiler_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(compiler main.cpp)
target_link_libraries(compiler PRIVATE compiler_core)
target_compile_options(compiler PRIVATE -Wall -Wextra -Wpedantic)
