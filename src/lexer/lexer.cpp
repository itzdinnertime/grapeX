// lexer.cpp: turns source text into tokens.
//
// Mental model: a cursor (position_) walks through source_ from left to right.
// Each call to next_token() skips whitespace, looks at the character under the
// cursor, decides what kind of token starts there, moves the cursor past it,
// and returns it.
//
// Example for "2 + 11":
//   next_token() -> {integer, span [0, 1), 1:1}   "2"
//   next_token() -> {plus,    span [2, 3), 1:3}   "+"
//   next_token() -> {integer, span [4, 6), 1:5}   "11"
//   next_token() -> {eof,     span [6, 6), 1:7}   empty (and eof forever after)
//
// A token stores offsets, not text. Use tok.span.text_in(source) to get
// the characters back.
//
// Reading order for newcomers: next_token() first, then the small helpers
// below it (peek, advance, at_end, skip_whitespace, read_integer, make_token).

#include "lexer.h"

#include <cctype>

namespace compiler
{
    // An unnamed namespace makes these helpers private to this file.
    namespace
    {
        // std::isdigit and std::isspace need an unsigned char value,
        // otherwise characters above 127 are undefined behaviour.
        bool is_digit(char c)
        {
            return std::isdigit(static_cast<unsigned char>(c)) != 0;
        }

        // True for spaces, tabs and newlines.
        bool is_space(char c)
        {
            return std::isspace(static_cast<unsigned char>(c)) != 0;
        }
    } // namespace

    // Only stores the text. position_, line_ and column_ already have their
    // starting values (0, 1, 1) from lexer.h.
    lexer::lexer(std::string_view source)
        : source_(source)
    {
    } // constructor

    // The main entry point. Returns one token per call.
    token lexer::next_token()
    {
        // 1. Whitespace never becomes a token, so step over it first.
        skip_whitespace();

        // 2. Remember where this token starts. By the time we build the token
        //    the cursor will have moved past it, so we must save these now.
        const std::size_t start = position_;
        const std::size_t start_line = line_;
        const std::size_t start_column = column_;

        // 3. Out of input: return eof. Calling again keeps returning eof.
        if (at_end())
        {
            return make_token(token_type::eof, start, start_line, start_column);
        }

        // 4. Numbers can be several characters long, so a helper reads them.
        const char c = peek();
        if (is_digit(c))
        {
            return read_integer();
        }

        // 5. Everything else is exactly one character. Step past it, then
        //    decide which kind it was.
        advance();
        switch (c)
        {
        case '+':
            return make_token(token_type::plus, start, start_line, start_column);
        case '-':
            return make_token(token_type::minus, start, start_line, start_column);
        case '*':
            return make_token(token_type::multiply, start, start_line, start_column);
        case '/':
            return make_token(token_type::divide, start, start_line, start_column);
        case '%':
            return make_token(token_type::modulus, start, start_line, start_column);
        case '(':
            return make_token(token_type::left_paren, start, start_line, start_column);
        case ')':
            return make_token(token_type::right_paren, start, start_line, start_column);
        default:
            // Unknown character such as '@'. Report it as an error token
            // instead of throwing, so the parser can print a good message.
            return make_token(token_type::error, start, start_line, start_column);
        }
    }

    // Look at the current character without moving the cursor.
    // Returns '\0' at the end, so callers never read past the text.
    char lexer::peek() const
    {
        return at_end() ? '\0' : source_[position_];
    }

    // Move the cursor forward by one character and keep line/column in sync.
    // This is the only function that changes position_, line_ or column_.
    void lexer::advance()
    {
        if (at_end())
        {
            return;
        }

        if (source_[position_] == '\n')
        {
            // Stepping over a newline: next character is on a new line.
            ++line_;
            column_ = 1;
        }
        else
        {
            ++column_;
        }
        ++position_;
    }

    // True once the cursor has moved past the last character.
    bool lexer::at_end() const
    {
        return position_ >= source_.size();
    }

    // Advance until the cursor is on something that is not whitespace.
    void lexer::skip_whitespace()
    {
        while (!at_end() && is_space(peek()))
        {
            advance();
        }
    }

    // Called when the cursor is on a digit. Keeps going while there are more
    // digits, so "11" becomes one token instead of two.
    // The token only records where the digits are; converting "11" to the
    // number 11 is a later stage's job.
    token lexer::read_integer()
    {
        const std::size_t start = position_;
        const std::size_t start_line = line_;
        const std::size_t start_column = column_;

        // peek() returns '\0' at the end, which is not a digit,
        // so this loop also stops at the end of the input.
        while (is_digit(peek()))
        {
            advance();
        }

        return make_token(token_type::integer, start, start_line, start_column);
    }

    // Package a finished token. Its span runs from start up to the cursor:
    //
    //   source_:  2   +   1 1
    //                     ^   ^
    //                 start   position_   -> span [4, 6), text "11"
    //
    // Only the two offsets are stored, so the token stays valid even after
    // the source string is gone.
    token lexer::make_token(token_type kind, std::size_t start,
                            std::size_t start_line, std::size_t start_column) const
    {
        return token{
            kind,
            source_span{start, position_},
            start_line,
            start_column,
        };
    }
} // namespace compiler
