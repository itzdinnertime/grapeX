#include <gtest/gtest.h>

#include <cstddef>
#include <string_view>
#include <vector>

#include "lexer/lexer.h"

using compiler::lexer;
using compiler::token;
using compiler::token_type;

namespace
{
    // Lexes the whole source and returns the kind of every token,
    // including the final eof.
    //   kinds_of("2+3") -> {integer, plus, integer, eof}
    std::vector<token_type> kinds_of(std::string_view source)
    {
        // Safety limit: if the lexer had a bug and never returned eof,
        // the test fails instead of hanging forever.
        constexpr std::size_t max_tokens = 1000;

        lexer lex{source};
        std::vector<token_type> kinds;

        while (kinds.size() < max_tokens)
        {
            const token tok = lex.next_token();
            kinds.push_back(tok.kind); // add first, so eof is included
            if (tok.kind == token_type::eof)
            {
                break;
            }
        }
        return kinds;
    }
} // namespace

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
} // SingleIntegerThenEof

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
    EXPECT_EQ(again.kind, token_type::eof);
} // EmptyInput

// Whitespaces are ignored
TEST(Lexer, WhitespaceIgnored)
{
    const std::string_view compact = "2+3";
    const std::string_view spaced = "2 + 3";
    lexer compact_lex{compact};
    lexer spaced_lex{spaced};

    // Same sequence of kinds, whether or not there are spaces.
    EXPECT_EQ(kinds_of(compact), kinds_of(spaced));

    const token c2 = compact_lex.next_token();
    EXPECT_EQ(c2.kind, token_type::integer);
    EXPECT_EQ(c2.span.text_in(compact), "2");
    EXPECT_EQ(c2.span.start, 0u);
    EXPECT_EQ(c2.span.end, 1u);
    EXPECT_EQ(c2.location.line, 1u);
    EXPECT_EQ(c2.location.column, 1u);

    const token cplus = compact_lex.next_token();
    EXPECT_EQ(cplus.kind, token_type::plus);
    EXPECT_EQ(cplus.span.text_in(compact), "+");
    EXPECT_EQ(cplus.span.start, 1u);
    EXPECT_EQ(cplus.span.end, 2u);
    EXPECT_EQ(cplus.location.line, 1u);
    EXPECT_EQ(cplus.location.column, 2u);

    const token c3 = compact_lex.next_token();
    EXPECT_EQ(c3.kind, token_type::integer);
    EXPECT_EQ(c3.span.text_in(compact), "3");
    EXPECT_EQ(c3.span.start, 2u);
    EXPECT_EQ(c3.span.end, 3u);
    EXPECT_EQ(c3.location.line, 1u);
    EXPECT_EQ(c3.location.column, 3u);

    const token s2 = spaced_lex.next_token();
    EXPECT_EQ(s2.kind, token_type::integer);
    EXPECT_EQ(s2.span.text_in(spaced), "2");
    EXPECT_EQ(s2.span.start, 0u);
    EXPECT_EQ(s2.span.end, 1u);
    EXPECT_EQ(s2.location.line, 1u);
    EXPECT_EQ(s2.location.column, 1u);

    const token splus = spaced_lex.next_token();
    EXPECT_EQ(splus.kind, token_type::plus);
    EXPECT_EQ(splus.span.text_in(spaced), "+");
    EXPECT_EQ(splus.span.start, 2u);
    EXPECT_EQ(splus.span.end, 3u);
    EXPECT_EQ(splus.location.line, 1u);
    EXPECT_EQ(splus.location.column, 3u);

    const token s3 = spaced_lex.next_token();
    EXPECT_EQ(s3.kind, token_type::integer);
    EXPECT_EQ(s3.span.text_in(spaced), "3");
    EXPECT_EQ(s3.span.start, 4u);
    EXPECT_EQ(s3.span.end, 5u);
    EXPECT_EQ(s3.location.line, 1u);
    EXPECT_EQ(s3.location.column, 5u);
} // WhitespaceIgnored

// Expect every kind of operator
TEST(Lexer, EveryOperator)
{
    const std::vector<token_type> expected{
        token_type::plus,
        token_type::minus,
        token_type::multiply,
        token_type::divide,
        token_type::modulus,
        token_type::left_paren,
        token_type::right_paren,
        token_type::eof};

    EXPECT_EQ(kinds_of("+-*/%()"), expected);
} // EveryOperator

// Check the full expression given
TEST(Lexer, FullExpression)
{
    const std::string_view expression = "2 + 3 * (4 - 1)";

    const std::vector<token_type> expected{
        token_type::integer,
        token_type::plus,
        token_type::integer,
        token_type::multiply,
        token_type::left_paren,
        token_type::integer,
        token_type::minus,
        token_type::integer,
        token_type::right_paren,
        token_type::eof,
    };

    EXPECT_EQ(kinds_of(expression), expected);
} // FullExpression

// Check the multidigit input
TEST(Lexer, MultiDigitInteger)
{
    const std::string_view source = "123 45";
    lexer lex{source};

    const token first = lex.next_token();
    EXPECT_EQ(first.kind, token_type::integer);
    EXPECT_EQ(first.span.text_in(source), "123");
    EXPECT_EQ(first.span.start, 0u);
    EXPECT_EQ(first.span.end, 3u);
    EXPECT_EQ(first.location.line, 1u);
    EXPECT_EQ(first.location.column, 1u);

    const token second = lex.next_token();
    EXPECT_EQ(second.kind, token_type::integer);
    EXPECT_EQ(second.span.text_in(source), "45");
    EXPECT_EQ(second.span.start, 4u);
    EXPECT_EQ(second.span.end, 6u);
    EXPECT_EQ(second.location.line, 1u);
    EXPECT_EQ(second.location.column, 5u);

    const token last = lex.next_token();
    EXPECT_EQ(last.kind, token_type::eof);
} // MultiDigitInteger

// An unknown character becomes an error token, and lexing carries on after it
TEST(Lexer, UnknownCharacterIsError)
{
    const std::string_view source = "2 @ 3";

    // The sequence: the @ is an error token, and the 3 is still lexed.
    const std::vector<token_type> expected{
        token_type::integer,
        token_type::error,
        token_type::integer,
        token_type::eof,
    };
    EXPECT_EQ(kinds_of(source), expected);

    // The error token points at the @, so an error message can say where it was.
    lexer lex{source};
    lex.next_token(); // skip the 2
    const token bad = lex.next_token();
    EXPECT_EQ(bad.kind, token_type::error);
    EXPECT_EQ(bad.span.text_in(source), "@");
    EXPECT_EQ(bad.span.start, 2u);
    EXPECT_EQ(bad.span.end, 3u);
    EXPECT_EQ(bad.location.line, 1u);
    EXPECT_EQ(bad.location.column, 3u);
} // UnknownCharacterIsError

// A newline moves to the next line and resets the column to 1
TEST(Lexer, LocationAcrossNewline)
{
    // Line 2 starts with two spaces, so 42 begins at column 3.
    //
    //   offset:  0  1   2  3  4  5
    //   char:    1  \n  _  _  4  2
    const std::string_view source = "1\n  42";
    lexer lex{source};

    const token one = lex.next_token();
    EXPECT_EQ(one.kind, token_type::integer);
    EXPECT_EQ(one.span.text_in(source), "1");
    EXPECT_EQ(one.location.line, 1u);
    EXPECT_EQ(one.location.column, 1u);

    const token forty_two = lex.next_token();
    EXPECT_EQ(forty_two.kind, token_type::integer);
    EXPECT_EQ(forty_two.span.text_in(source), "42");
    EXPECT_EQ(forty_two.span.start, 4u); // offsets count the \n as a character
    EXPECT_EQ(forty_two.span.end, 6u);
    EXPECT_EQ(forty_two.location.line, 2u);
    EXPECT_EQ(forty_two.location.column, 3u);

    const token last = lex.next_token();
    EXPECT_EQ(last.kind, token_type::eof);
    EXPECT_EQ(last.location.line, 2u);
} // LocationAcrossNewline
