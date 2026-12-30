#include <algorithm>
#include <array>
#include <limits>
#include <stdexcept>
#include <vector>

#include "gtest_common.hpp"
#include "trace_times.hpp"

namespace
{
using Intervals         = std::vector<std::array<long long, 2>>;
constexpr auto MIN_TIME = std::numeric_limits<long long>::min();
constexpr auto MAX_TIME = std::numeric_limits<long long>::max();

void check_times(const Intervals& cpu, const Intervals& gpu, const std::vector<long long>& expected)
{
  EXPECT_EQ(trace_times::trace_times(cpu, gpu), expected);
  EXPECT_EQ(trace_times::trace_times_sorted(cpu, gpu), expected);
}

TEST(TraceTimes, EmptyAndSingleDeviceTraces)
{
  check_times({}, {}, {0, 0, 0});
  check_times({{1, 4}, {8, 10}}, {}, {5, 0, 0});
  check_times({}, {{-3, 2}}, {0, 5, 0});
}

TEST(TraceTimes, PartialOverlap)
{
  check_times({{1, 6}}, {{4, 10}}, {3, 4, 2});
}

TEST(TraceTimes, TouchingEndpointsAndEmptyIntervals)
{
  check_times({{0, 3}, {5, 5}}, {{3, 7}, {1, 1}}, {3, 4, 0});
}

TEST(TraceTimes, UnsortedNestedAndDuplicateIntervalsCountOnce)
{
  check_times({{4, 8}, {1, 6}, {2, 3}, {1, 6}}, {{5, 10}, {3, 7}, {4, 5}}, {2, 2, 5});
}

TEST(TraceTimes, SimultaneousStartsAndEnds)
{
  check_times({{0, 4}, {4, 9}}, {{0, 4}, {4, 9}}, {0, 0, 9});
}

TEST(TraceTimes, IdleGapExceedsSignedRange)
{
  check_times({{MIN_TIME, MIN_TIME + 1}}, {{1, 2}}, {1, 1, 0});
}

TEST(TraceTimes, EachBucketMayReachSignedLimit)
{
  check_times({{MIN_TIME, -1}}, {{0, MAX_TIME}}, {MAX_TIME, MAX_TIME, 0});
}

TEST(TraceTimes, RejectsReversedIntervals)
{
  for (auto solve : {trace_times::trace_times, trace_times::trace_times_sorted})
  {
    EXPECT_THROW(solve({{3, 1}}, {}), std::invalid_argument);
    EXPECT_THROW(solve({}, {{3, 1}}), std::invalid_argument);
  }
}

TEST(TraceTimes, RejectsSingleSpanAndAccumulatedOverflow)
{
  for (auto solve : {trace_times::trace_times, trace_times::trace_times_sorted})
  {
    EXPECT_THROW(solve({{MIN_TIME, 0}}, {{MIN_TIME, 0}}), std::overflow_error);
    EXPECT_THROW(solve({}, {{MIN_TIME, -1}, {0, 1}}), std::overflow_error);
  }
}

bool is_active(const Intervals& intervals, int tick)
{
  return std::ranges::any_of(intervals, [tick](const auto& interval) {
    return interval[0] <= tick && tick < interval[1];
  });
}

TEST(TraceTimes, ExhaustiveSmallTracesMatchPerTickOracle)
{
  // All ordered traces of up to two intervals with endpoints in [-2, 2].
  Intervals choices;
  for (int start = -2; start <= 2; ++start)
  {
    for (int end = start; end <= 2; ++end)
    {
      choices.push_back({start, end});
    }
  }
  std::vector<Intervals> traces(1);
  for (auto first : choices)
  {
    traces.push_back({first});
    for (auto second : choices)
    {
      traces.push_back({first, second});
    }
  }

  for (const auto& cpu : traces)
  {
    for (const auto& gpu : traces)
    {
      std::vector<long long> expected(3);
      for (int t = -2; t < 2; ++t)
      {
        const bool c = is_active(cpu, t);
        const bool g = is_active(gpu, t);
        expected[0] += c && !g;
        expected[1] += g && !c;
        expected[2] += c && g;
      }
      check_times(cpu, gpu, expected);
      if (HasFailure())
      {
        FAIL() << "CPU " << testing::PrintToString(cpu) << ", GPU " << testing::PrintToString(gpu);
      }
    }
  }
}
} // namespace
