#include "parser.hpp"

#include <charconv>
#include <system_error>
#include <memory>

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

    // The tightest level: a number, or a whole ( expression ).
    std::unique_ptr<expression> parser::parse_factor()
    {
        if (current_.kind == token_type::integer)
        {
            const token number_token = current_;

            int value = 0;
            const std::string_view text = number_token.span.text_in(source_);
            const auto result = std::from_chars(text.data(), text.data() + text.size(), value);

            if (result.ec != std::errc{})
            {
                throw parse_error("number too big", number_token.location);
            }

            advance();

            auto node = std::make_unique<expression>();

            node->node = number_expression{value, number_token.span};

            return node;
        }

        if (match(token_type::left_paren))
        {
            auto inner = parse_expression();
            expect(token_type::right_paren, "expected ')'");
            return inner;
        }

        throw parse_error("expected a number or '('", current_.location);
    }
}