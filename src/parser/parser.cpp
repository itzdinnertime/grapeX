#include "parser.hpp"

namespace compiler
{
    parser::parser(std::string_view source)
        : source_(source),
          lexer_(source),
          current_(lexer_.next_token())
    {
    } // constructor

    // Move to the next token. The lexer does the real work;
    // the parser just remembers which token it's looking at.
    void parser::advance()
    {
        current_ = lexer_.next_token();
    }

    bool parser::match(token_type kind)
    {
        if (current_.kind == kind)
        {
            advance();
            return true;
        }

        return false;
    }

    void parser::expect(token_type kind, const std::string &message)
    {
        if (match(kind) == false)
        {
            throw parse_error(message, current_.location);
        }
    }
}