#pragma once

#include <memory>
#include <variant>

#include "lexer/token.hpp"

namespace compiler
{
    // Forward declaration: says "expression exists", details come below.
    // Enough for binary_expression to hold a std::unique_ptr<expression>.
    struct expression;

    struct number_expression
    {
        int value = 0;
        source_span span{}; // where the number was in the source
    };

    enum class binary_operator
    {
        plus,
        minus,
        multiply,
        divide,
        modulus,
    };

    struct binary_expression
    {
        binary_operator op;
        std::unique_ptr<expression> left;
        std::unique_ptr<expression> right;
    };

    struct expression
    {
        std::variant<number_expression, binary_expression> node;
    };
} // namespace compiler
