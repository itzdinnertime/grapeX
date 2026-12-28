#include "lexer.h"

#include <cctype>

namespace compiler
{
    namespace
    {
        // std::isdigit and std::isspace need an unsigned char value,
        // otherwise characters above 127 are undefined behaviour.
        bool is_digit(char c)
        {
            return std::isdigit(static_cast<unsigned char>(c)) != 0;
        }

        bool is_space(char c)
        {
            return std::isspace(static_cast<unsigned char>(c)) != 0;
        }
    } // namespace

    lexer::lexer(std::string_view source)
        : source_(source)
    {
    }

    token lexer::next_token()
    {
        skip_whitespace();

        const std::size_t start = position_;
        const std::size_t start_line = line_;
        const std::size_t start_column = column_;

        if (at_end())
        {
            return make_token(token_type::eof, start, start_line, start_column);
        }

        const char c = peek();
        if (is_digit(c))
        {
            return read_integer();
        }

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
            return make_token(token_type::error, start, start_line, start_column);
        }
    }

    char lexer::peek() const
    {
        return at_end() ? '\0' : source_[position_];
    }

    void lexer::advance()
    {
        if (at_end())
        {
            return;
        }

        if (source_[position_] == '\n')
        {
            ++line_;
            column_ = 1;
        }
        else
        {
            ++column_;
        }
        ++position_;
    }

    bool lexer::at_end() const
    {
        return position_ >= source_.size();
    }

    void lexer::skip_whitespace()
    {
        while (!at_end() && is_space(peek()))
        {
            advance();
        }
    }

    token lexer::read_integer()
    {
        const std::size_t start = position_;
        const std::size_t start_line = line_;
        const std::size_t start_column = column_;

        while (is_digit(peek()))
        {
            advance();
        }

        return make_token(token_type::integer, start, start_line, start_column);
    }

    token lexer::make_token(token_type kind, std::size_t start,
                            std::size_t start_line, std::size_t start_column) const
    {
        return token{
            kind,
            source_.substr(start, position_ - start),
            start_line,
            start_column,
        };
    }
} // namespace compiler
