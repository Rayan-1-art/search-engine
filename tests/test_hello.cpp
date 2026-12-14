#include <gtest/gtest.h>
#include "search/hello.hpp"

TEST(HelloTest, ReturnsHello) {
    EXPECT_EQ(hello(), "hello");
}
