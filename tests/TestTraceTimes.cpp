#include "TraceTimes.hpp"
#include "GTestCommon.hpp"

#include <array>
#include <limits>
#include <stdexcept>
#include <vector>

namespace {
using Intervals = std::vector<std::array<long long, 2>>;
constexpr auto kMin = std::numeric_limits<long long>::min();
constexpr auto kMax = std::numeric_limits<long long>::max();

void CheckTimes(const Intervals& cpu, const Intervals& gpu,
                const std::vector<long long>& expected) {
  EXPECT_EQ(TraceTimes::trace_times(cpu, gpu), expected);
  EXPECT_EQ(TraceTimes::trace_times_sorted(cpu, gpu), expected);
}

TEST(TraceTimes, EmptyAndSingleDeviceTraces) {
  CheckTimes({}, {}, {0, 0, 0});
  CheckTimes({{1, 4}, {8, 10}}, {}, {5, 0, 0});
  CheckTimes({}, {{-3, 2}}, {0, 5, 0});
}

TEST(TraceTimes, PartialOverlap) {
  CheckTimes({{1, 6}}, {{4, 10}}, {3, 4, 2});
}

TEST(TraceTimes, TouchingEndpointsAndEmptyIntervals) {
  CheckTimes({{0, 3}, {5, 5}}, {{3, 7}, {1, 1}}, {3, 4, 0});
}

TEST(TraceTimes, UnsortedNestedAndDuplicateIntervalsCountOnce) {
  CheckTimes({{4, 8}, {1, 6}, {2, 3}, {1, 6}},
             {{5, 10}, {3, 7}, {4, 5}}, {2, 2, 5});
}

TEST(TraceTimes, SimultaneousStartsAndEnds) {
  CheckTimes({{0, 4}, {4, 9}}, {{0, 4}, {4, 9}}, {0, 0, 9});
}

TEST(TraceTimes, IdleGapExceedsSignedRange) {
  CheckTimes({{kMin, kMin + 1}}, {{1, 2}}, {1, 1, 0});
}

TEST(TraceTimes, EachBucketMayReachSignedLimit) {
  CheckTimes({{kMin, -1}}, {{0, kMax}}, {kMax, kMax, 0});
}

TEST(TraceTimes, RejectsReversedIntervals) {
  for (auto solve : {TraceTimes::trace_times, TraceTimes::trace_times_sorted}) {
    EXPECT_THROW(solve({{3, 1}}, {}), std::invalid_argument);
    EXPECT_THROW(solve({}, {{3, 1}}), std::invalid_argument);
  }
}

TEST(TraceTimes, RejectsSingleSpanAndAccumulatedOverflow) {
  for (auto solve : {TraceTimes::trace_times, TraceTimes::trace_times_sorted}) {
    EXPECT_THROW(solve({{kMin, 0}}, {{kMin, 0}}), std::overflow_error);
    EXPECT_THROW(solve({}, {{kMin, -1}, {0, 1}}), std::overflow_error);
  }
}

bool IsActive(const Intervals& intervals, int tick) {
  for (const auto& [start, end] : intervals) {
    if (start <= tick && tick < end) return true;
  }
  return false;
}

TEST(TraceTimes, ExhaustiveSmallTracesMatchPerTickOracle) {
  // All ordered traces of up to two intervals with endpoints in [-2, 2].
  Intervals choices;
  for (int start = -2; start <= 2; ++start) {
    for (int end = start; end <= 2; ++end) choices.push_back({start, end});
  }
  std::vector<Intervals> traces(1);
  for (auto first : choices) {
    traces.push_back({first});
    for (auto second : choices) traces.push_back({first, second});
  }

  for (const auto& cpu : traces) {
    for (const auto& gpu : traces) {
      std::vector<long long> expected(3);
      for (int t = -2; t < 2; ++t) {
        const bool c = IsActive(cpu, t);
        const bool g = IsActive(gpu, t);
        expected[0] += c && !g;
        expected[1] += g && !c;
        expected[2] += c && g;
      }
      CheckTimes(cpu, gpu, expected);
      if (HasFailure()) {
        FAIL() << "CPU " << testing::PrintToString(cpu) << ", GPU "
               << testing::PrintToString(gpu);
      }
    }
  }
}
}  // namespace
