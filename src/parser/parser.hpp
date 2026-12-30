#pragma once

#include "lexer/lexer.hpp"
#include "ast/expression.hpp"

#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>

namespace compiler
{
    // The error the parser throws when the input isn't a valid expression,
    // e.g. "2 + * 3" or "(2 + 3" with no closing paren.
    //
    // It inherits from std::runtime_error, so it already has a message
    // (read it with what()), and adds where in the source the problem is.
    class parse_error : public std::runtime_error
    {
    public:
        parse_error(const std::string &message, source_location where)
            : std::runtime_error(message), location(where)
        {
        }

        source_location location;
    };

    class parser
    {
    public:
        explicit parser(std::string_view source);

        std::unique_ptr<expression> parse();

    private:
        std::unique_ptr<expression> parse_expression();

        std::unique_ptr<expression> parse_term();

        std::unique_ptr<expression> parse_factor();

        void advance();

        bool match(token_type kind);

        // Step past a token of this kind, or throw parse_error with
        // `message` if it isn't there.
        void expect(token_type kind, const std::string &message);

        std::string_view source_;

        lexer lexer_;

        token current_;
    };
} // namespace compiler