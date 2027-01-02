#include <algorithm>
#include <array>
#include <cstddef>
#include <numeric>
#include <span>
#include <vector>

#include "assign_counters.hpp"
#include "gtest_common.hpp"

namespace
{
using assign_counters::assign_counters;

constexpr long long MAX_ARRIVAL = 1'000'000'000'000'000LL;
constexpr int MAX_DURATION      = 1'000'000'000;
constexpr int MAX_COUNT         = 200'000;

// Reference model for small schedules. Scan counters in ID order and choose
// the earliest possible start. Strict comparison preserves the lowest ID on ties.
std::vector<int> simulate(const std::vector<long long>& arrivals, const std::vector<int>& durations, int k)
{
  std::vector<long long> available(k, 0);
  std::vector<int> result;
  result.reserve(arrivals.size());
  for (std::size_t i = 0; i < arrivals.size(); ++i)
  {
    int selected = 0;
    auto start   = std::max(arrivals[i], available[0]);
    for (int id = 1; id < k; ++id)
    {
      const auto candidate = std::max(arrivals[i], available[id]);
      if (candidate < start)
      {
        start    = candidate;
        selected = id;
      }
    }
    available[selected] = start + durations[i];
    result.push_back(selected);
  }
  return result;
}

TEST(AssignCounters, EmptyQueue)
{
  EXPECT_TRUE(assign_counters({}, {}, 1).empty());
}

TEST(AssignCounters, MismatchedInputsReturnEmpty)
{
  EXPECT_TRUE(assign_counters({}, std::array{2}, 2).empty());
  EXPECT_TRUE(assign_counters(std::array{0LL}, {}, 2).empty());
  EXPECT_TRUE(assign_counters(std::array{0LL, 1LL}, std::array{2}, 2).empty());
  EXPECT_TRUE(assign_counters(std::array{0LL}, std::array{2, 1}, 2).empty());
}

TEST(AssignCounters, NonpositiveCounterCount)
{
  EXPECT_TRUE(assign_counters(std::array{4LL}, std::array{1}, 0).empty());
  EXPECT_TRUE(assign_counters(std::array{4LL}, std::array{1}, -1).empty());
}

TEST(AssignCounters, OnlySelectedSubspansAreScheduled)
{
  constexpr std::array ARRIVALS{0LL, 2LL, 2LL, 4LL, 9LL};
  constexpr std::array DURATIONS{9, 2, 5, 1, 7};
  const auto arrivals  = std::span{ARRIVALS}.subspan(1, 3);
  const auto durations = std::span{DURATIONS}.subspan(1, 3);
  EXPECT_EQ(assign_counters(arrivals, durations, 3), (std::vector<int>{0, 1, 0}));
}

TEST(AssignCounters, SingleCounterHandlesWaitingAndIdlePeriods)
{
  EXPECT_EQ(assign_counters(std::array{0LL, 0LL, 2LL, 100LL}, std::array{3, 5, 1, 2}, 1),
            (std::vector<int>{0, 0, 0, 0}));
}

TEST(AssignCounters, OneCustomerWithMaximumCountersGetsZero)
{
  EXPECT_EQ(assign_counters(std::array{MAX_ARRIVAL}, std::array{MAX_DURATION}, MAX_COUNT), std::vector<int>{0});
}

TEST(AssignCounters, SimultaneousArrivalsKeepInputOrder)
{
  EXPECT_EQ(assign_counters(std::array{0LL, 0LL, 0LL, 0LL, 0LL, 0LL}, std::array{8, 1, 3, 2, 7, 1}, 3),
            (std::vector<int>{0, 1, 2, 1, 1, 2}));
}

TEST(AssignCounters, ExactCompletionBeatsUnusedHigherId)
{
  // At time 2 counter 0 has just finished and counter 2 has never been used.
  EXPECT_EQ(assign_counters(std::array{0LL, 0LL, 2LL}, std::array{2, 5, 1}, 3), (std::vector<int>{0, 1, 0}));
}

TEST(AssignCounters, EarliestCompletionWinsWhenAllBusy)
{
  EXPECT_EQ(assign_counters(std::array{0LL, 1LL, 2LL}, std::array{10, 2, 1}, 2), (std::vector<int>{0, 1, 1}));
}

TEST(AssignCounters, WaitedServiceStartsWhenCounterIsFree)
{
  // Customer 2 waits until time 3 and finishes at 6. Counter 0 becomes free first at 5.
  EXPECT_EQ(assign_counters(std::array{0LL, 0LL, 0LL, 0LL}, std::array{5, 3, 3, 1}, 2), (std::vector<int>{0, 1, 1, 0}));
}

TEST(AssignCounters, WaitingCustomersShareSimultaneousCompletionsInIdOrder)
{
  // All three initial checkouts finish at time 7.
  EXPECT_EQ(assign_counters(std::array{0LL, 1LL, 2LL, 3LL, 4LL, 5LL}, std::array{7, 6, 5, 4, 3, 2}, 3),
            (std::vector<int>{0, 1, 2, 0, 1, 2}));
}

TEST(AssignCounters, LongIdleGapRestoresLowestIdPriority)
{
  // Counters finish in order 1, 2, 0. All are available at the next arrival.
  EXPECT_EQ(assign_counters(std::array{0LL, 0LL, 0LL, 10LL, 10LL, 10LL}, std::array{8, 2, 3, 2, 2, 2}, 3),
            (std::vector<int>{0, 1, 2, 0, 1, 2}));
}

TEST(AssignCounters, LowestAvailableIdWinsWhileCounterZeroIsBusy)
{
  EXPECT_EQ(assign_counters(std::array{0LL, 0LL, 0LL, 6LL, 6LL}, std::array{9, 5, 1, 1, 1}, 3),
            (std::vector<int>{0, 1, 2, 1, 2}));
}

TEST(AssignCounters, BacklogPreservesArrivalOrderAcrossTiedFinishes)
{
  EXPECT_EQ(assign_counters(std::array{0LL, 0LL, 1LL, 1LL, 3LL, 3LL}, std::array{5, 2, 3, 1, 6, 1}, 2),
            (std::vector<int>{0, 1, 1, 0, 1, 0}));
}

TEST(AssignCounters, LargeTimestampsKeepOneUnitDifferences)
{
  const std::vector<long long> arrivals{MAX_ARRIVAL - 2, MAX_ARRIVAL - 1, MAX_ARRIVAL, MAX_ARRIVAL};
  EXPECT_EQ(assign_counters(arrivals, std::array{3, 1, MAX_DURATION, 2}, 2), (std::vector<int>{0, 1, 1, 0}));
}

TEST(AssignCounters, MaximumBacklogAccumulatesBeyond32Bits)
{
  const std::vector<long long> arrivals(MAX_COUNT, MAX_ARRIVAL);
  const std::vector<int> durations(MAX_COUNT, MAX_DURATION);
  const auto assigned = assign_counters(arrivals, durations, 2);
  ASSERT_EQ(assigned.size(), arrivals.size());
  for (std::size_t i = 0; i < assigned.size(); ++i)
  {
    ASSERT_EQ(assigned[i], static_cast<int>(i % 2)) << "customer " << i;
  }
}

TEST(AssignCounters, MaximumSimultaneousArrivalsUseEveryCounterOnce)
{
  const std::vector<long long> arrivals(MAX_COUNT, 0);
  const std::vector<int> durations(MAX_COUNT, 1);
  std::vector<int> expected(MAX_COUNT);
  std::iota(expected.begin(), expected.end(), 0);
  EXPECT_EQ(assign_counters(arrivals, durations, MAX_COUNT), expected);
}

TEST(AssignCounters, MatchesIndependentSimulationForShortSchedules)
{
  // Fix the first arrival at zero. Enumerate durations and all subsequent
  // gaps, covering simultaneous arrivals, overlaps and idle periods.
  constexpr std::array GAPS{0, 1, 4};
  constexpr std::array DURATIONS{1, 2, 3};
  std::size_t patterns = DURATIONS.size();
  for (std::size_t n = 1; n <= 5; ++n)
  {
    std::vector<long long> arrivals(n, 0);
    std::vector<int> durations(n);
    for (std::size_t pattern = 0; pattern < patterns; ++pattern)
    {
      auto digits = pattern;
      for (std::size_t i = 0; i < n; ++i)
      {
        durations[i] = DURATIONS[digits % DURATIONS.size()];
        digits /= DURATIONS.size();
        if (i > 0)
        {
          arrivals[i] = arrivals[i - 1] + GAPS[digits % GAPS.size()];
          digits /= GAPS.size();
        }
      }
      for (int k = 1; k <= 4; ++k)
      {
        ASSERT_EQ(assign_counters(arrivals, durations, k), simulate(arrivals, durations, k))
          << "arrivals = " << ::testing::PrintToString(arrivals)
          << ", durations = " << ::testing::PrintToString(durations) << ", k = " << k;
      }
    }
    patterns *= GAPS.size() * DURATIONS.size();
  }
}
} // namespace
