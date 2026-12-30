#pragma once

#include <string_view>
#include <cstddef>

namespace compiler
{

    enum class token_type
    {
        plus,        // +
        minus,       // -
        multiply,    // *
        divide,      // /
        left_paren,  // (
        right_paren, // )
        modulus,     // %
        integer,     // integer "3"
        eof,         // end of file
        error        // ex: @
    };

    // Where a token sits in the source, as character offsets.
    // It covers [start, end): start is included, end is not.
    //
    //   source:  "2 + 11"
    //             012345
    //   "11" ->  {start: 4, end: 6}
    struct source_span
    {
        std::size_t start;
        std::size_t end;

        std::size_t length() const { return end - start; }

        // The characters this span covers. Needs the same source the
        // lexer read, because a span only stores offsets, not text.
        std::string_view text_in(std::string_view source) const
        {
            return source.substr(start, length());
        }
    };

    // A human-readable position, for error messages like "line 2, column 5".
    // Both count from 1.
    struct source_location
    {
        std::size_t line;
        std::size_t column;
    };

    struct token
    {
        token_type kind;          // what category it is: plus, integer, ...
        source_span span;         // where its characters are in the source
        source_location location; // line and column where it starts
    };
} // namespace compiler