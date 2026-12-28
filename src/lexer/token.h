#pragma once

#include <string_view>
#include <cstddef>

namespace compiler
{

    enum class token_type
    {
        plus,
        minus,
        multiply,
        divide,
        left_paren,
        right_paren,
        modulus,
        integer,
        eof,
        error
    };

    struct token
    {
        token_type kind;       // what category it is: plus, integer, ...
        std::string_view text; // the exact characters, e.g. "11" or "+"
        std::size_t line;      // where it starts, counting from 1
        std::size_t column;
    };
} // namespace compiler