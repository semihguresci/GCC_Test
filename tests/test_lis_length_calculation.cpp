#include <limits>
#include <vector>

#include "gtest_common.hpp"
#include "lis_length_calculation.hpp"

static bool is_strictly_increasing(const std::vector<int>& v)
{
  for (std::size_t i = 1; i < v.size(); ++i)
  {
    if (!(v[i - 1] < v[i]))
    {
      return false;
    }
  }
  return true;
}

static bool is_subsequence(const std::vector<int>& a, const std::vector<int>& sub)
{
  std::size_t j = 0;
  for (std::size_t i = 0; i < a.size() && j < sub.size(); ++i)
  {
    if (a[i] == sub[j])
    {
      ++j;
    }
  }
  return j == sub.size();
}

static bool is_non_decreasing(const std::vector<int>& v)
{
  for (std::size_t i = 1; i < v.size(); ++i)
  {
    if (v[i - 1] > v[i])
    {
      return false;
    }
  }
  return true;
}

TEST(LIS, GivenExample)
{
  std::vector<int> a = {0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15};
  EXPECT_EQ(LongestIncreasingSubsequence::length<int>(a), 6U);
}

TEST(LIS, Empty)
{
  std::vector<int> a;
  EXPECT_EQ(LongestIncreasingSubsequence::length<int>(a), 0U);
}

TEST(LIS, Single)
{
  std::vector<int> a = {42};
  EXPECT_EQ(LongestIncreasingSubsequence::length<int>(a), 1U);
}

TEST(LIS, StrictlyIncreasing)
{
  std::vector<int> a = {1, 2, 3, 4, 5};
  EXPECT_EQ(LongestIncreasingSubsequence::length<int>(a), 5U);
}

TEST(LIS, StrictlyDecreasing)
{
  std::vector<int> a = {5, 4, 3, 2, 1};
  EXPECT_EQ(LongestIncreasingSubsequence::length<int>(a), 1U);
}

TEST(LIS, WithDuplicatesStrictlyIncreasingMeansNoEquals)
{
  std::vector<int> a = {2, 2, 2, 2};
  EXPECT_EQ(LongestIncreasingSubsequence::length<int>(a), 1U);
}

TEST(LIS, MixedNegatives)
{
  std::vector<int> a = {-1, -2, -3, 0, 1};
  // One LIS: -3, 0, 1
  EXPECT_EQ(LongestIncreasingSubsequence::length<int>(a), 3U);
}

TEST(LIS, LargeValues)
{
  using Value          = long long;
  std::vector<Value> a = {std::numeric_limits<Value>::min(), 0, 1, 2, std::numeric_limits<Value>::max()};
  EXPECT_EQ(LongestIncreasingSubsequence::length<Value>(a), 5U);
}

TEST(LNDS, AllowsEquals)
{
  std::vector<int> a = {2, 2, 2, 2};
  auto seq           = LongestNonDecreasingSubsequence::sequence<int>(a);

  EXPECT_EQ(seq.size(), 4U);
  EXPECT_TRUE(is_non_decreasing(seq));
  EXPECT_TRUE(is_subsequence(a, seq));
}

TEST(LNDS, MixedWithDuplicates)
{
  std::vector<int> a = {3, 1, 2, 2, 2, 1, 4};
  // One LNDS: 1,2,2,2,4 (length 5)
  auto seq = LongestNonDecreasingSubsequence::sequence<int>(a);

  EXPECT_EQ(seq.size(), 5U);
  EXPECT_TRUE(is_non_decreasing(seq));
  EXPECT_TRUE(is_subsequence(a, seq));
}

TEST(LNDS, Empty)
{
  std::vector<int> a;
  auto seq = LongestNonDecreasingSubsequence::sequence<int>(a);
  EXPECT_TRUE(seq.empty());
}

TEST(LISSeq, GivenExample)
{
  std::vector<int> a = {0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15};

  auto lis = LongestIncreasingSubsequence::sequence<int>(a);

  EXPECT_EQ(lis.size(), 6U);
  EXPECT_TRUE(is_strictly_increasing(lis));
  EXPECT_TRUE(is_subsequence(a, lis));

  // One valid LIS is {0,2,6,9,11,15}, but there are others.
}

TEST(LISSeq, Empty)
{
  std::vector<int> a;
  auto lis = LongestIncreasingSubsequence::sequence<int>(a);
  EXPECT_TRUE(lis.empty());
}

TEST(LISSeq, AllEqual)
{
  std::vector<int> a = {2, 2, 2, 2};
  auto lis           = LongestIncreasingSubsequence::sequence<int>(a);
  EXPECT_EQ(lis.size(), 1U);
  EXPECT_TRUE(is_strictly_increasing(lis));
  EXPECT_TRUE(is_subsequence(a, lis));
}

TEST(LISSeq, Decreasing)
{
  std::vector<int> a = {5, 4, 3, 2, 1};
  auto lis           = LongestIncreasingSubsequence::sequence<int>(a);
  EXPECT_EQ(lis.size(), 1U);
  EXPECT_TRUE(is_strictly_increasing(lis));
  EXPECT_TRUE(is_subsequence(a, lis));
}

TEST(LISSeq, Mixed)
{
  std::vector<int> a = {3, 1, 2, 1, 8, 5, 6};
  auto lis           = LongestIncreasingSubsequence::sequence<int>(a);

  EXPECT_EQ(lis.size(), 4U); // e.g. 1,2,5,6
  EXPECT_TRUE(is_strictly_increasing(lis));
  EXPECT_TRUE(is_subsequence(a, lis));
}
