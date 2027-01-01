#include <algorithm>
#include <array>
#include <cstddef>
#include <iterator>
#include <span>
#include <vector>

#include "gtest_common.hpp"
#include "longest_regression.hpp"

namespace
{
using longest_regression::longest_regression;

// Build each possible nonempty run and count the individual corrections it needs.
int brute_force(std::span<const int> status, int k)
{
  int best = 0;
  for (std::size_t left = 0; left < status.size(); ++left)
  {
    for (std::size_t right = left + 1; right <= status.size(); ++right)
    {
      int edits = 0;
      for (std::size_t i = 0; i < status.size(); ++i)
      {
        const int target = left <= i && i < right ? 1 : 0;
        edits += status[i] != target ? 1 : 0;
      }
      if (edits <= k)
      {
        best = std::max(best, static_cast<int>(right - left));
      }
    }
  }
  return best;
}

TEST(LongestRegression, SingleBuild)
{
  EXPECT_EQ(longest_regression(std::array{0}, 0), 0);
  EXPECT_EQ(longest_regression(std::array{0}, 1), 1);
  EXPECT_EQ(longest_regression(std::array{1}, 0), 1);
  EXPECT_EQ(longest_regression(std::array{1}, 1), 1);
}

TEST(LongestRegression, AllNormalBuildsRequireOneEditPerBuild)
{
  constexpr std::array STATUS{0, 0, 0, 0, 0};
  EXPECT_EQ(longest_regression(STATUS, 0), 0);
  EXPECT_EQ(longest_regression(STATUS, 3), 3);
  EXPECT_EQ(longest_regression(STATUS, 5), 5);
}

TEST(LongestRegression, UnusedEditsAreAllowed)
{
  constexpr std::array STATUS{1, 1, 1, 1};
  EXPECT_EQ(longest_regression(STATUS, 0), 4);
  EXPECT_EQ(longest_regression(STATUS, 4), 4);
}

TEST(LongestRegression, RunCanTouchEitherBoundary)
{
  EXPECT_EQ(longest_regression(std::array{1, 1, 1, 0, 0, 0, 0, 0}, 0), 3);
  EXPECT_EQ(longest_regression(std::array{0, 0, 0, 1, 1}, 0), 2);
}

TEST(LongestRegression, SeparatedRunsCanBeImpossible)
{
  EXPECT_EQ(longest_regression(std::array{1, 0, 1}, 0), 0);
  EXPECT_EQ(longest_regression(std::array{1, 0, 1, 0, 1}, 1), 0);
}

TEST(LongestRegression, RegressionsOutsideTheRunCostEdits)
{
  // Bridging the gap costs two edits. With one edit we must remove one endpoint.
  EXPECT_EQ(longest_regression(std::array{1, 0, 0, 1}, 1), 1);
}

TEST(LongestRegression, FillingAGapMergesRuns)
{
  EXPECT_EQ(longest_regression(std::array{0, 1, 1, 0, 1, 1, 0}, 1), 5);
}

TEST(LongestRegression, RemovesAnOutlierAndFillsAGap)
{
  // Clear the first build and fill the gap between the last two pairs.
  EXPECT_EQ(longest_regression(std::array{1, 0, 0, 0, 1, 1, 0, 1, 1}, 2), 5);
}

TEST(LongestRegression, OnlyTheSelectedSubspanCounts)
{
  constexpr std::array STATUS{1, 0, 1, 1, 1, 0, 1};
  EXPECT_EQ(longest_regression(std::span{STATUS}.subspan(1, 5), 0), 3);
}

TEST(LongestRegression, MatchesEveryShortBinaryInputAndBudget)
{
  for (unsigned n = 1; n <= 10; ++n)
  {
    std::vector<int> status(n);
    for (unsigned mask = 0; mask < (1U << n); ++mask)
    {
      for (unsigned i = 0; i < n; ++i)
      {
        status[i] = static_cast<int>((mask >> i) & 1U);
      }
      for (int k = 0; k <= std::ssize(status); ++k)
      {
        ASSERT_EQ(longest_regression(status, k), brute_force(status, k))
          << "status = " << ::testing::PrintToString(status) << ", k = " << k;
      }
    }
  }
}

TEST(LongestRegression, MaximumSizeWithDecreasingPrefixes)
{
  const std::vector<int> status(200'000, 0);
  EXPECT_EQ(longest_regression(status, 0), 0);
  EXPECT_EQ(longest_regression(status, 199'999), 199'999);
}

TEST(LongestRegression, MaximumSizeWithRepeatedPrefixes)
{
  std::vector<int> status(200'000, 0);
  for (std::size_t i = 1; i < status.size(); i += 2)
  {
    status[i] = 1;
  }
  // An alternating interval has at most one more one than zero.
  EXPECT_EQ(longest_regression(status, 99'998), 0);
  EXPECT_EQ(longest_regression(status, 99'999), 199'999);
  EXPECT_EQ(longest_regression(status, 100'000), 200'000);
}
} // namespace
