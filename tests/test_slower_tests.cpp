#include <numeric>
#include <stdexcept>
#include <vector>

#include "gtest_common.hpp"
#include "slower_tests.hpp"

namespace
{
using Measurements = std::vector<std::vector<int>>;

void check_regressions(
  const Measurements& baseline, const Measurements& current, int percent, const std::vector<int>& expected)
{
  SCOPED_TRACE(percent);
  EXPECT_EQ(slower_tests::slower_tests_sorted(baseline, current, percent), expected);
  EXPECT_EQ(slower_tests::slower_tests_nth(baseline, current, percent), expected);
  EXPECT_EQ(slower_tests::slower_tests_optimized(baseline, current, percent), expected);
}

TEST(SlowerTests, EmptyInput)
{
  check_regressions({}, {}, 10, {});
}

TEST(SlowerTests, RejectsUnpairedBenchmarks)
{
  for (auto solve :
       {slower_tests::slower_tests_sorted, slower_tests::slower_tests_nth, slower_tests::slower_tests_optimized})
  {
    EXPECT_THROW(solve({{100}}, {}, 10), std::invalid_argument);
    EXPECT_THROW(solve({}, {{100}}, 10), std::invalid_argument);
  }
}

TEST(SlowerTests, IncludesExactThresholdAndReturnsIndicesInOrder)
{
  check_regressions(
    {{100}, {100}, {100}, {100}, {100}, {100}}, {{110}, {109}, {90}, {111}, {100}, {110}}, 10, {0, 3, 5});
}

TEST(SlowerTests, UsesMediansDespiteOutliersDuplicatesAndUnequalRowLengths)
{
  // Median pairs are (100, 110), (5, 5), (40, 43), and (20, 23).
  const Measurements baseline{{1000, 1, 100}, {10, 1, 5}, {40}, {20, 20, 900, 1, 20}};
  const Measurements current{{110}, {1, 1000, 5, 4, 5}, {43, 1, 900}, {90, 23, 1}};
  check_regressions(baseline, current, 10, {0, 3});
}

TEST(SlowerTests, NoChangeOrSpeedupIsNotARegression)
{
  check_regressions({{1}, {99}, {3, 8, 2}}, {{1}, {98}, {3, 2, 8}}, 1, {});
}

TEST(SlowerTests, RoundsFractionalCutoffsUpForEveryAllowedPercentage)
{
  // Relative to 101 us, p percent requires p + p/100 extra microseconds.
  // For 1 <= p <= 100 the least whole-number increase is always p + 1.
  for (int percent = 1; percent <= 100; ++percent)
  {
    check_regressions({{101}, {101}}, {{101 + percent}, {102 + percent}}, percent, {1});
  }
}

TEST(SlowerTests, DistinguishesLargeProductsOneUnitApart)
{
  // At 99%, the first row misses the threshold by only 0.01 us.
  check_regressions(
    {{499'999'999}, {499'999'999}, {500'000'000}}, {{994'999'998}, {994'999'999}, {995'000'000}}, 99, {1, 2});
}

TEST(SlowerTests, OneHundredPercentRequiresDoublingWithoutOverflow)
{
  check_regressions({{1}, {500'000'000}, {500'000'001}, {1'000'000'000}},
                    {{2}, {1'000'000'000}, {1'000'000'000}, {1'000'000'000}},
                    100,
                    {0, 1});
}

TEST(SlowerTests, ExactCutoffRequiresAMajorityInEitherDirection)
{
  // Exactly three of five qualify in rows 0 and 2. Only two qualify in rows 1 and 3.
  const Measurements baseline{{100}, {100}, {101, 100, 100, 101, 99}, {101, 100, 100, 101, 101}};
  const Measurements current{{109, 110, 110, 109, 111}, {109, 110, 110, 109, 109}, {110}, {110}};
  check_regressions(baseline, current, 10, {0, 2});
}

TEST(SlowerTests, ShorterRowAlternatesAtLargeFractionalCutoffs)
{
  // A 99% increase from 499,999,999 needs at least 994,999,999 us.
  const std::vector<int> low{500'000'000, 1, 499'999'999};
  const std::vector<int> high{1'000'000'000, 994'999'999, 1};
  const Measurements baseline{
    low,
    {500'000'000, 1, 499'999'999, 500'000'000, 2},
    low,
    {500'000'000, 1, 500'000'000, 499'999'999, 500'000'000},
  };
  const Measurements current{
    {994'999'999, 1, 994'999'998, 1'000'000'000, 994'999'999},
    high,
    {994'999'998, 1, 994'999'998, 1'000'000'000, 994'999'999},
    high,
  };
  check_regressions(baseline, current, 99, {0, 1});
}

TEST(SlowerTests, PreservesTheOriginalMeasurementOrder)
{
  const std::vector<int> before{7, 1, 5, 9, 3};
  const std::vector<int> after{6, 8, 2, 10, 4};
  const Measurements baseline{before};
  const Measurements current{after};
  for (auto solve :
       {slower_tests::slower_tests_sorted, slower_tests::slower_tests_nth, slower_tests::slower_tests_optimized})
  {
    EXPECT_EQ(solve(baseline, current, 20), std::vector<int>{0});
    EXPECT_EQ(baseline, Measurements{before});
    EXPECT_EQ(current, Measurements{after});
  }
}

TEST(SlowerTests, MaximumBenchmarkCount)
{
  const Measurements baseline(100'000, {100});
  Measurements current = baseline;
  current.front()[0]   = 101;
  current.back()[0]    = 101;
  check_regressions(baseline, current, 1, {0, 99'999});
}

TEST(SlowerTests, LargestPossibleOddRow)
{
  Measurements baseline(1);
  baseline.front().resize(199'999);
  std::iota(baseline.front().rbegin(), baseline.front().rend(), 1);
  check_regressions(baseline, {{200'000}}, 100, {0});
}
} // namespace
