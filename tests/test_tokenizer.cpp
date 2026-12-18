#include <gtest/gtest.h>
#include <string>
#include <vector>
#include "search/tokenizer.hpp"

struct TokenizeCase {
    std::string input;
    std::vector<std::string> expected;
};

TEST(TokenizerTest, TableOfCases) {
    const std::vector<TokenizeCase> cases = {
        {"The Quick, brown FOX!", {"the", "quick", "brown", "fox"}},
        {"",                      {}},
        {"   ",                   {}},
        {"hello---world",         {"hello", "world"}},
        {"Route 66",              {"route", "66"}},
        {"don't",                 {"don", "t"}},
    };
    for (const TokenizeCase& c : cases) {
        SCOPED_TRACE("input: \"" + c.input + "\"");
        EXPECT_EQ(tokenize(c.input), c.expected);
    }
}
