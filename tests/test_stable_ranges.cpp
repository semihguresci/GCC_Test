#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <numeric>
#include <span>
#include <vector>

#include "gtest_common.hpp"
#include "stable_ranges.hpp"

namespace
{
using stable_ranges::stable_ranges;

constexpr int LOW  = std::numeric_limits<int>::min();
constexpr int HIGH = std::numeric_limits<int>::max();

// Enumerate every nonempty interval independently of the sliding window.
long long brute_force(std::span<const int> values, int limit)
{
  long long count = 0;
  for (std::size_t first = 0; first < values.size(); ++first)
  {
    int minimum = values[first];
    int maximum = values[first];
    for (std::size_t last = first; last < values.size(); ++last)
    {
      minimum = std::min(minimum, values[last]);
      maximum = std::max(maximum, values[last]);
      if (static_cast<long long>(maximum) - minimum <= limit)
      {
        ++count;
      }
    }
  }
  return count;
}

TEST(StableRanges, EmptyInputAndSingletons)
{
  EXPECT_EQ(stable_ranges({}, 0), 0);
  EXPECT_EQ(stable_ranges(std::array{LOW}, 0), 1);
  EXPECT_EQ(stable_ranges(std::array{HIGH}, HIGH), 1);
}

TEST(StableRanges, NegativeLimitExcludesEvenEqualValues)
{
  EXPECT_EQ(stable_ranges(std::array{5, 5, 5}, -1), 0);
  EXPECT_EQ(stable_ranges(std::array{0}, LOW), 0);
}

TEST(StableRanges, ZeroLimitCountsEachRunOfEqualValues)
{
  // Runs of lengths 3, 2 and 1 contribute 6 + 3 + 1 ranges.
  EXPECT_EQ(stable_ranges(std::array{4, 4, 4, 2, 2, 4}, 0), 10);
}

TEST(StableRanges, SpreadExactlyAtTheLimitIsValid)
{
  constexpr std::array VALUES{-2, 1, -2, 1};
  EXPECT_EQ(stable_ranges(VALUES, 3), 10);
  EXPECT_EQ(stable_ranges(VALUES, 2), 4);
}

TEST(StableRanges, AdjacentGapsCanHideALargerSpread)
{
  // Every pair of neighbors qualifies, but no length-three range does.
  EXPECT_EQ(stable_ranges(std::array{0, 2, 4, 6}, 2), 7);
  EXPECT_EQ(stable_ranges(std::array{6, 4, 2, 0}, 2), 7);
}

TEST(StableRanges, OneOutlierCanEvictSeveralIndices)
{
  // The new 7 invalidates every start before it. The next 6 can pair with it.
  EXPECT_EQ(stable_ranges(std::array{1, 2, 3, 7, 6}, 2), 9);
}

TEST(StableRanges, NewestEqualExtremaRemainAfterOlderCopiesExpire)
{
  // Both the repeated minimum (1) and repeated maximum (4) affect later windows.
  EXPECT_EQ(stable_ranges(std::array{1, 3, 1, 4, 2, 4, 1}, 2), 13);
}

TEST(StableRanges, CountsAllValidSuffixesAtEachEndpoint)
{
  // Successive endpoints contribute 1, 2, 3, 4 and 2 ranges.
  EXPECT_EQ(stable_ranges(std::array{4, 2, 2, 3, 5}, 2), 12);
}

TEST(StableRanges, UsesOnlyTheSelectedConstSubspan)
{
  constexpr std::array VALUES{9, -3, -1, 0, 3, -2, 9};
  EXPECT_EQ(stable_ranges(std::span{VALUES}.subspan(1, 5), 3), 9);
}

TEST(StableRanges, SpreadCanExceedTheLargestInt)
{
  // Even the largest int limit cannot cover the distance between these two values.
  EXPECT_EQ(stable_ranges(std::array{LOW, HIGH}, HIGH), 2);
  EXPECT_EQ(stable_ranges(std::array{HIGH, LOW}, HIGH), 2);
  EXPECT_EQ(stable_ranges(std::array{LOW, -1, 0}, HIGH), 5);
  EXPECT_EQ(stable_ranges(std::array{LOW, LOW + 1, HIGH - 1, HIGH}, 1), 6);
}

TEST(StableRanges, CountExceedsSigned32BitRange)
{
  const std::vector<int> values(200'000, 42);
  EXPECT_EQ(stable_ranges(values, 0), 20'000'100'000LL);
}

TEST(StableRanges, LongMonotoneRunsExerciseBothDeques)
{
  std::vector<int> values(200'000);
  std::iota(values.begin(), values.end(), 0);
  EXPECT_EQ(stable_ranges(values, 199'999), 20'000'100'000LL);
  std::reverse(values.begin(), values.end());
  EXPECT_EQ(stable_ranges(values, 199'999), 20'000'100'000LL);
}

TEST(StableRanges, MatchesBruteForceOnEveryShortThreeValueSequence)
{
  constexpr std::array ALPHABET{-2, 0, 1};
  std::size_t patterns = 1;
  for (std::size_t n = 0; n <= 7; ++n)
  {
    std::vector<int> values(n);
    for (std::size_t pattern = 0; pattern < patterns; ++pattern)
    {
      // Base-three digits select each possible sequence exactly once.
      auto digits = pattern;
      for (int& value : values)
      {
        value = ALPHABET[digits % ALPHABET.size()];
        digits /= ALPHABET.size();
      }
      for (int limit = -1; limit <= 3; ++limit)
      {
        ASSERT_EQ(stable_ranges(values, limit), brute_force(values, limit))
          << "values = " << ::testing::PrintToString(values) << ", limit = " << limit;
      }
    }
    patterns *= ALPHABET.size();
  }
}
} // namespace
