#include "gtest_common.hpp"
#include "longest_distinct_subarray.hpp"

TEST(LongestDistinctSubarrayLen, Empty)
{
  std::vector<int> a;
  EXPECT_EQ(LongestDistinctSubarray::get(a), 0U);
}

TEST(LongestDistinctSubarrayLen, SingleElement)
{
  std::vector<int> a{42};
  EXPECT_EQ(LongestDistinctSubarray::get(a), 1U);
}

TEST(LongestDistinctSubarrayLen, AllUnique)
{
  std::vector<int> a{1, 2, 3, 4, 5};
  EXPECT_EQ(LongestDistinctSubarray::get(a), 5U);
}

TEST(LongestDistinctSubarrayLen, AllSame)
{
  std::vector<int> a{7, 7, 7, 7};
  EXPECT_EQ(LongestDistinctSubarray::get(a), 1U);
}

TEST(LongestDistinctSubarrayLen, AdjacentDuplicate)
{
  std::vector<int> a{1, 2, 2, 3};
  // best is [1,2] or [2,3]
  EXPECT_EQ(LongestDistinctSubarray::get(a), 2U);
}

TEST(LongestDistinctSubarrayLen, NonAdjacentDuplicateForcesLeftJump)
{
  std::vector<int> a{1, 2, 3, 1, 4};
  // when seeing 1 again, left jumps; best is [2,3,1,4] length 4
  EXPECT_EQ(LongestDistinctSubarray::get(a), 4U);
}

TEST(LongestDistinctSubarrayLen, RepeatedPattern)
{
  std::vector<int> a{1, 2, 3, 1, 2, 3};
  // best is 3: [1,2,3]
  EXPECT_EQ(LongestDistinctSubarray::get(a), 3U);
}

TEST(LongestDistinctSubarrayLen, ExampleFromPrompt)
{
  std::vector<int> a{5, 1, 3, 5, 2, 3, 4, 1};
  EXPECT_EQ(LongestDistinctSubarray::get(a), 5U);
}

TEST(LongestDistinctSubarrayLen, WorksWithStrings)
{
  std::vector<std::string> a{"a", "b", "c", "a", "d", "e"};
  // best is ["b","c","a","d","e"] length 5
  EXPECT_EQ(LongestDistinctSubarray::get(a), 5U);
}

TEST(LongestDistinctSubarrayLen, LargeDuplicateAtEnd)
{
  std::vector<int> a{0, 1, 2, 3, 4, 0};
  // best is 5: [0,1,2,3,4]
  EXPECT_EQ(LongestDistinctSubarray::get(a), 5U);
}
