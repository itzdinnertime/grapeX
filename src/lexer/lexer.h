#pragma once

#include "token.h"

#include <cstddef>
#include <string_view>

namespace compiler
{
    class lexer
    {
    public:
        // constructor
        explicit lexer(std::string_view source);

        // reads forward from the cursor and returns one token otherwise eof
        token next_token();

    private:
        // return char under cursor without moving it
        char peek() const;

        // move the cursor forward one char, updates position
        void advance();

        // return true once cursor has gone past the last char
        bool at_end() const;

        // calls advance() past spaces, tabs, and newlines
        void skip_whitespace();

        // keeps advancing while there are more digits
        token read_integer();

        // Builds a token from source_[start, position_).
        token make_token(token_type kind, std::size_t start,
                         std::size_t start_line, std::size_t start_column) const;

        std::string_view source_;
        std::size_t position_ = 0; // index of the next character to read
        std::size_t line_ = 1;
        std::size_t column_ = 1;
    };
} // namespace compiler
