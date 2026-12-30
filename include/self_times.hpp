/*
 Stack, recursion, nested function calls, performance profiling, trace analysis.

A single-threaded application records function calls as a sequence of events.

Each event contains three integers.
{timestamp, functionId, eventType}

Event type	Meaning
0	Function execution starts
1	Function execution ends
Your task is to calculate the exclusive execution time of each function, excluding time spent executing its child functions.
Rules
- Functions can call other functions.
- Recursive function calls are allowed.
- Events are sorted by timestamp.
- Events with identical timestamps must be processed in input order.
- Intervals follow the [start, end) convention.
- Idle periods are ignored.
- Return {-1} if the execution trace is invalid.
Constraints
- 1 ≤ n ≤ 200,000
- 0 ≤ events.size() ≤ 200,000
- 0 ≤ timestamp ≤ 2 × 10⁹
- 0 ≤ functionId < n
*/

#ifndef SELF_TIMES_HPP
#define SELF_TIMES_HPP

#include <array>
#include <cstddef>
#include <span>
#include <vector>

namespace self_times
{
using Event = std::array<int, 3>;

[[nodiscard]] inline std::vector<long long> self_times(int n, std::span<const Event> events)
{
  constexpr int START = 0;
  constexpr int END   = 1;
  constexpr int IDLE  = -1;

  if (n < 1 || n > 200'000 || events.size() > 200'000 || events.size() % 2 != 0)
  {
    return {-1};
  }

  std::vector<long long> totals(static_cast<std::size_t>(n), 0);

  std::vector<int> callers; // Only suspended callers are on the stack.

  int active         = IDLE;
  long long previous = 0LL;

  for (const auto& [time, id, type] : events)
  {
    if (time < previous || time > 2'000'000'000 || id < 0 || id >= n)
    {
      return {-1};
    }

    // The active function owns [previous, time). Charge it before this event
    // changes which function is running.
    if (active != IDLE)
    {
      totals[static_cast<std::size_t>(active)] += time - previous;
    }
    previous = time;

    if (type == START)
    {
      if (active != IDLE)
      {
        callers.push_back(active);
      }
      active = id;
      continue;
    }

    if (type != END || id != active)
    {
      return {-1};
    }

    if (callers.empty())
    {
      active = IDLE;
    }
    else
    {
      active = callers.back();
      callers.pop_back();
    }
  }

  if (active != IDLE)
  {
    return {-1};
  }
  return totals;
}
} // namespace self_times
#endif //SELF_TIMES_HPP
