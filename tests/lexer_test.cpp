#include <gtest/gtest.h>

#include <string_view>

#include "lexer/lexer.h"

using compiler::lexer;
using compiler::token;
using compiler::token_type;

// Sample test: a single integer, then eof.
// Checks every field of the token, so it shows the whole token API.
TEST(Lexer, SingleIntegerThenEof)
{
    // Keep the source in a variable: text_in() needs the same string.
    const std::string_view source = "42";
    lexer lex{source};

    // First token: the number.
    const token number = lex.next_token();
    EXPECT_EQ(number.kind, token_type::integer);
    EXPECT_EQ(number.span.text_in(source), "42");
    EXPECT_EQ(number.span.start, 0u);
    EXPECT_EQ(number.span.end, 2u);
    EXPECT_EQ(number.location.line, 1u);
    EXPECT_EQ(number.location.column, 1u);

    // Second token: end of input, an empty span right after "42".
    const token end = lex.next_token();
    EXPECT_EQ(end.kind, token_type::eof);
    EXPECT_EQ(end.span.length(), 0u);
    EXPECT_EQ(end.location.column, 3u);
}

// Empty input gives a single eof token
TEST(Lexer, EmptyInput)
{
    const std::string_view source = "";
    lexer lex{source};

    const token end = lex.next_token();
    EXPECT_EQ(end.kind, token_type::eof);
    EXPECT_EQ(end.span.text_in(source), "");
    EXPECT_EQ(end.span.start, 0u);
    EXPECT_EQ(end.span.end, 0u);
    EXPECT_EQ(end.location.line, 1u);
    EXPECT_EQ(end.location.column, 1u);

    const token again = lex.next_token();
    EXPECT_EQ(end.kind, token_type::eof);
}
