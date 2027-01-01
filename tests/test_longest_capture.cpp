#include <algorithm>
#include <array>
#include <cstddef>
#include <numeric>
#include <set>
#include <span>
#include <vector>

#include "gtest_common.hpp"
#include "longest_capture.hpp"

namespace
{
using longest_capture::longest_capture;

// Rebuild the dictionary for each start so the reference never needs to evict an event.
int brute_force(const std::vector<int>& trace, const std::array<int, 3>& cost, long long budget)
{
  int best = 0;
  for (std::size_t left = 0; left < trace.size(); ++left)
  {
    std::set<int> types;
    long long used = 0;
    for (std::size_t right = left; right < trace.size(); ++right)
    {
      const int id = trace[right];
      if (types.insert(id).second)
      {
        used += cost[id];
      }
      if (used > budget)
      {
        break;
      }
      best = std::max(best, static_cast<int>(right - left + 1));
    }
  }
  return best;
}

TEST(LongestCapture, EmptyTrace)
{
  EXPECT_EQ(longest_capture({}, std::array{4, 3, 2}, 10), 0);
}

TEST(LongestCapture, NoTypeFits)
{
  constexpr std::array TRACE{0, 0, 1, 2, 1};
  constexpr std::array COST{4, 3, 2};
  EXPECT_EQ(longest_capture(TRACE, COST, 0), 0);
  EXPECT_EQ(longest_capture(TRACE, COST, 1), 0);
}

TEST(LongestCapture, SingleEventAtTheBudgetBoundary)
{
  constexpr std::array TRACE{0};
  constexpr std::array COST{4};
  EXPECT_EQ(longest_capture(TRACE, COST, 3), 0);
  EXPECT_EQ(longest_capture(TRACE, COST, 4), 1);
}

TEST(LongestCapture, RepeatedTypesAreChargedOnlyOnce)
{
  constexpr std::array TRACE{0, 1, 0, 0, 1, 0};
  constexpr std::array COST{4, 3, 2};
  EXPECT_EQ(longest_capture(TRACE, COST, 7), 6);
}

TEST(LongestCapture, DifferentTypesWithEqualCostsAreChargedSeparately)
{
  constexpr std::array TRACE{0, 1, 1, 0, 2};
  constexpr std::array COST{3, 3, 3};
  EXPECT_EQ(longest_capture(TRACE, COST, 3), 2);
  EXPECT_EQ(longest_capture(TRACE, COST, 6), 4);
}

TEST(LongestCapture, OnlyTheLastOccurrenceReleasesMemory)
{
  // Adding type 2 evicts the first 0 and the 1. The second 0 still costs four bytes.
  constexpr std::array TRACE{0, 1, 0, 2, 2, 2};
  EXPECT_EQ(longest_capture(TRACE, std::array{4, 3, 2}, 7), 4);
}

TEST(LongestCapture, ChargesATypeAgainAfterEviction)
{
  constexpr std::array TRACE{0, 1, 1, 0, 0, 0};
  EXPECT_EQ(longest_capture(TRACE, std::array{4, 3}, 4), 3);
}

TEST(LongestCapture, OneArrivalCanEvictSeveralTypes)
{
  constexpr std::array TRACE{0, 1, 2, 2, 2, 2};
  EXPECT_EQ(longest_capture(TRACE, std::array{2, 3, 5}, 5), 4);
}

TEST(LongestCapture, UnaffordableEventSplitsTheTrace)
{
  // The longest contiguous capture is the three events between the two expensive ones.
  constexpr std::array TRACE{0, 0, 1, 0, 0, 0, 1, 0};
  EXPECT_EQ(longest_capture(TRACE, std::array{1, 9}, 1), 3);
}

TEST(LongestCapture, ReadsOnlyTheSelectedConstSubspans)
{
  constexpr std::array TRACE{0, 1, 0, 1, 0};
  constexpr std::array COST{100, 4, 3};
  EXPECT_EQ(longest_capture(std::span{TRACE}.subspan(1, 3), std::span{COST}.subspan(1), 7), 3);
}

TEST(LongestCapture, DictionaryCostExceedsSigned32BitRange)
{
  constexpr std::array TRACE{0, 1, 2};
  constexpr std::array COST{1'000'000'000, 1'000'000'000, 1'000'000'000};
  EXPECT_EQ(longest_capture(TRACE, COST, 2'999'999'999LL), 2);
  EXPECT_EQ(longest_capture(TRACE, COST, 3'000'000'000LL), 3);
}

TEST(LongestCapture, MaximumFrequencyAtHighestEventId)
{
  const std::vector<int> trace(200'000, 199'999);
  const std::vector<int> cost(200'000, 1'000'000'000);
  EXPECT_EQ(longest_capture(trace, cost, 1'000'000'000), 200'000);
}

TEST(LongestCapture, MaximumNumberOfDistinctTypes)
{
  std::vector<int> trace(200'000);
  std::iota(trace.begin(), trace.end(), 0);
  const std::vector<int> cost(trace.size(), 1'000'000'000);
  EXPECT_EQ(longest_capture(trace, cost, 199'999'999'999'999LL), 199'999);
  EXPECT_EQ(longest_capture(trace, cost, 1'000'000'000'000'000LL), 200'000);
}

TEST(LongestCapture, MatchesEveryShortThreeTypeTraceAndBudget)
{
  constexpr std::array COST{4, 3, 2};
  int patterns = 1;
  for (std::size_t n = 0; n <= 6; ++n)
  {
    std::vector<int> trace(n);
    for (int pattern = 0; pattern < patterns; ++pattern)
    {
      // The base-three digits enumerate all traces of this length, including leading zeros.
      int digits = pattern;
      for (int& id : trace)
      {
        id = digits % 3;
        digits /= 3;
      }
      for (int budget = 0; budget <= 9; ++budget)
      {
        ASSERT_EQ(longest_capture(trace, COST, budget), brute_force(trace, COST, budget))
          << "trace = " << ::testing::PrintToString(trace) << ", budget = " << budget;
      }
    }
    patterns *= 3;
  }
}
} // namespace
