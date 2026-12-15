#include <gtest/gtest.h>
#include "search/tokenizer.hpp"

TEST(TokenizerTest, LowercasesAndStripsPunctuation) {
    std::vector<std::string> expected = {"the", "quick", "brown", "fox"};
    EXPECT_EQ(tokenize("The Quick, brown FOX!"), expected);
}
