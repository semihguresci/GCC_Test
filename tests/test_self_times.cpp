#include <array>
#include <cstddef>
#include <vector>

#include "gtest_common.hpp"
#include "self_times.hpp"

namespace
{
using Events        = std::vector<std::array<int, 3>>;
using Totals        = std::vector<long long>;
constexpr int START = 0;
constexpr int END   = 1;

// Reference implementation: the running function stays on top of the stack.
Totals full_stack_times(int n, const Events& events)
{
  if (n < 1 || n > 200'000 || events.size() > 200'000 || events.size() % 2 != 0)
  {
    return {-1};
  }

  Totals totals(static_cast<std::size_t>(n), 0);
  std::vector<int> calls;

  long long previous = 0;

  for (const auto& [time, id, type] : events)
  {
    if (id < 0 || id >= n || time < previous || time > 2'000'000'000)
    {
      return {-1};
    }
    if (!calls.empty())
    {
      totals[static_cast<std::size_t>(calls.back())] += time - previous;
    }
    if (type == START)
    {
      calls.push_back(id);
    }
    else if (type == END)
    {
      if (calls.empty() || calls.back() != id)
      {
        return {-1};
      }

      calls.pop_back();
    }
    else
    {
      return {-1};
    }
    previous = time;
  }

  if (!calls.empty())
  {
    return {-1};
  }
  return totals;
}

void check_times(int n, const Events& events, const Totals& expected)
{
  EXPECT_EQ(full_stack_times(n, events), expected);
  EXPECT_EQ(self_times::self_times(n, events), expected);
}

TEST(SelfTimes, EmptyTraceReturnsOneZeroPerFunction)
{
  check_times(3, {}, {0, 0, 0});
}

TEST(SelfTimes, HalfOpenIntervalsIgnoreInitialAndIntermediateIdleTime)
{
  // Function 2 runs for one tick and then four more. Function 1 never runs.
  check_times(3, {{7, 2, START}, {8, 2, END}, {20, 0, START}, {22, 0, END}, {50, 2, START}, {54, 2, END}}, {2, 0, 5});
}

TEST(SelfTimes, OnlyTheSuspendedParentCanReturnAfterItsChild)
{
  // Function 0 owns [0,1) and [3,5). Function 1 has already returned at t=3.
  check_times(2, {{0, 0, START}, {1, 1, START}, {3, 1, END}, {5, 0, END}}, {3, 2});
  check_times(2, {{0, 0, START}, {1, 1, START}, {3, 1, END}, {5, 1, END}}, {-1});
}

TEST(SelfTimes, ResumedParentOwnsTheIntervalBeforeCallingItself)
{
  // Restoring the child by mistake charges [2,7) to function 1, yet every END can still match.
  check_times(2, {{0, 0, START}, {1, 1, START}, {2, 1, END}, {7, 0, START}, {8, 0, END}, {9, 0, END}}, {8, 1});
}

TEST(SelfTimes, ParentResumesAfterEachChildAndGrandchild)
{
  // Function 0 owns [0,2), [7,8) and [11,13). Function 1 owns [2,3) and [5,7).
  check_times(
    4,
    {{0, 0, START}, {2, 1, START}, {3, 2, START}, {5, 2, END}, {7, 1, END}, {8, 3, START}, {11, 3, END}, {13, 0, END}},
    {5, 3, 2, 3});
}

TEST(SelfTimes, DirectRecursionAccumulatesWithoutDoubleCounting)
{
  check_times(2, {{0, 0, START}, {1, 0, START}, {2, 1, START}, {5, 1, END}, {6, 0, END}, {10, 0, END}}, {7, 3});
}

TEST(SelfTimes, MutualRecursionResumesTheCorrectCaller)
{
  check_times(2, {{2, 0, START}, {4, 1, START}, {6, 0, START}, {9, 0, END}, {12, 1, END}, {14, 0, END}}, {7, 5});
}

TEST(SelfTimes, SameTimestampPreservesInputOrder)
{
  check_times(2, {{0, 0, START}, {4, 0, END}, {4, 1, START}, {7, 1, END}}, {4, 3});
  // Swapping the two events at t=4 makes function 0 return while function 1 is active.
  check_times(2, {{0, 0, START}, {4, 1, START}, {4, 0, END}, {7, 1, END}}, {-1});
}

TEST(SelfTimes, ZeroDurationCallsStillAffectTheStack)
{
  check_times(2, {{5, 0, START}, {5, 1, START}, {5, 1, END}, {5, 0, END}}, {0, 0});
  check_times(2, {{5, 0, START}, {5, 1, START}, {5, 0, END}, {5, 1, END}}, {-1});
}

TEST(SelfTimes, RejectsEndWithoutAnActiveCall)
{
  check_times(1, {{0, 0, END}}, {-1});
  // Even length bypasses the early parity check.
  check_times(1, {{0, 0, END}, {1, 0, START}}, {-1});
  check_times(1, {{0, 0, START}, {2, 0, END}, {3, 0, END}}, {-1});
}

TEST(SelfTimes, RejectsOutOfOrderReturns)
{
  check_times(2, {{0, 0, START}, {1, 1, START}, {2, 0, END}, {3, 1, END}}, {-1});
}

TEST(SelfTimes, RejectsUnfinishedCalls)
{
  check_times(1, {{0, 0, START}}, {-1});
  check_times(2, {{0, 0, START}, {1, 1, START}}, {-1});
  check_times(2, {{0, 0, START}, {2, 1, START}, {3, 1, END}}, {-1});
}

TEST(SelfTimes, RejectsUnknownEventTypesEvenWhenTheIdMatches)
{
  check_times(1, {{0, 0, START}, {5, 0, 2}}, {-1});
  check_times(1, {{0, 0, START}, {5, 0, -1}}, {-1});
}

TEST(SelfTimes, RejectsOutOfRangeFunctionIds)
{
  check_times(2, {{0, -1, START}, {5, -1, END}}, {-1});
  check_times(2, {{0, 2, START}, {5, 2, END}}, {-1});
}

TEST(SelfTimes, RejectsDecreasingTimestampsEvenAcrossIdlePeriods)
{
  check_times(1, {{8, 0, START}, {7, 0, END}}, {-1});
  check_times(1, {{1, 0, START}, {7, 0, END}, {6, 0, START}, {9, 0, END}}, {-1});
}

TEST(SelfTimes, RejectsInvalidFunctionCountsAndTimestamps)
{
  check_times(0, {}, {-1});
  check_times(200'001, {}, {-1});
  check_times(1, {{-1, 0, START}, {0, 0, END}}, {-1});
  check_times(1, {{0, 0, START}, {2'000'000'001, 0, END}}, {-1});
}

TEST(SelfTimes, MaximumNumberOfSequentialCalls)
{
  Events events;
  events.reserve(200'000);
  for (int i = 0; i < 100'000; ++i)
  {
    events.push_back({i, i % 2, START});
    events.push_back({i + 1, i % 2, END});
  }
  check_times(2, events, {50'000, 50'000});

  // One more complete call exceeds the limit without breaking the nesting.
  events.push_back({100'000, 0, START});
  events.push_back({100'001, 0, END});
  check_times(2, events, {-1});
}

TEST(SelfTimes, MaximumDepthFunctionCountAndTimestamp)
{
  constexpr int FUNCTION_COUNT      = 200'000;
  constexpr std::size_t EVENT_COUNT = 200'000;
  constexpr int DEPTH               = EVENT_COUNT / 2;
  constexpr int LAST_TIME           = 2'000'000'000;
  Events events;
  events.reserve(EVENT_COUNT);
  for (int id = FUNCTION_COUNT - DEPTH; id < FUNCTION_COUNT; ++id)
  {
    events.push_back({0, id, START});
  }
  for (int id = FUNCTION_COUNT - 1; id >= FUNCTION_COUNT - DEPTH; --id)
  {
    events.push_back({LAST_TIME, id, END});
  }

  // All frames span the full interval, but only the deepest frame executes.
  Totals expected(FUNCTION_COUNT, 0);
  expected.back() = LAST_TIME;
  check_times(FUNCTION_COUNT, events, expected);
}
} // namespace
