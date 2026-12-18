#include <gtest/gtest.h>
#include "search/index.hpp"

class IndexTest : public ::testing::Test {
protected:
    void SetUp() override {
        index.add_document("the quick brown fox");  // id 0
        index.add_document("the lazy dog");         // id 1
        index.add_document("quick brown dog");      // id 2
    }
    Index index;
};

TEST_F(IndexTest, CountsDocuments) {
    EXPECT_EQ(index.num_documents(), 3u);
}

TEST_F(IndexTest, SingleTermFindsAllMatches) {
    auto r = index.search("quick");
    ASSERT_EQ(r.size(), 2u);
    EXPECT_EQ(r[0].doc_id, 0u);
    EXPECT_EQ(r[1].doc_id, 2u);
}

TEST_F(IndexTest, UnknownTermGivesNothing) {
    EXPECT_TRUE(index.search("zzz").empty());
}

TEST_F(IndexTest, EmptyQueryGivesNothing) {
    EXPECT_TRUE(index.search("").empty());
}

TEST_F(IndexTest, MoreMatchingTermsRankHigher) {
    auto r = index.search("brown fox");  // OR semantics
    ASSERT_EQ(r.size(), 2u);
    EXPECT_EQ(r[0].doc_id, 0u);          // has both terms
    EXPECT_EQ(r[1].doc_id, 2u);          // has only "brown"
    EXPECT_GT(r[0].score, r[1].score);
}

TEST_F(IndexTest, RareTermScoresHigherThanCommonTerm) {
    auto rare = index.search("fox");     // 1 doc
    auto common = index.search("the");   // 2 docs
    ASSERT_FALSE(rare.empty());
    ASSERT_FALSE(common.empty());
    EXPECT_GT(rare[0].score, common[0].score);
}

TEST_F(IndexTest, LimitIsRespected) {
    EXPECT_EQ(index.search("the quick brown dog fox lazy", 1).size(), 1u);
}
