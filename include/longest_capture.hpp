/*
Imagine you are developing a GPU performance profiler that records different types of events.

Each event type requires a dictionary entry that consumes a certain amount of memory.
Event ID	Event type	Memory cost
0	Draw call	4 bytes
1	Memory transfer	3 bytes
2	Compute dispatch	2 bytes
An event type consumes memory only once, regardless of how many times it appears in the selected window.

You are given three inputs.
- trace — The chronological sequence of events.
- cost — The memory requirement of each event type.
- budget — The maximum available dictionary memory.
Your task is to find the longest contiguous sequence of events that fits within the memory budget.
Constraints
- 0 <= trace.size() <= 200,000
- 1 <= cost.size() <= 200,000
- 0 <= trace[i] < cost.size()
- 1 <= cost[i] <= 10^9
- 0 <= budget <= 10^15
*/

#ifndef LONGEST_CAPTURE_HPP
#define LONGEST_CAPTURE_HPP

#include <algorithm>
#include <span>
#include <vector>

namespace longest_capture
{
[[nodiscard]] inline int longest_capture(std::span<const int> trace, std::span<const int> cost, long long budget)
{
  if (trace.empty() || budget == 0)
  {
    return 0;
  }

  const int n = static_cast<int>(trace.size());
  std::vector<int> frequency(cost.size(), 0);

  long long memory_used = 0;
  int left              = 0;
  int max_length        = 0;

  for (int right = 0; right < n; ++right)
  {
    const int incoming = trace[right];
    ++frequency[incoming];

    // Charge the dictionary entry only when this event type
    // appears in the current window for the first time.
    if (frequency[incoming] == 1)
    {
      memory_used += cost[incoming];
    }
    while (memory_used > budget)
    {
      const int outgoing = trace[left];
      ++left;
      --frequency[outgoing];
      // Release the dictionary entry only after the final
      // occurence of this event type leaves the window.
      if (frequency[outgoing] == 0)
      {
        memory_used -= cost[outgoing];
      }
    }
    max_length = std::max(max_length, right - left + 1);
  }
  return max_length;
}
} // namespace longest_capture
#endif //LONGEST_CAPTURE_HPP
