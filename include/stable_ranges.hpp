/*
Sliding window, monotonic deque, subarray counting

Imagine you are analyzing GPU benchmark results across consecutive frames.

For each frame, you calculate the difference between the observed execution time and the expected execution time.
values = {2, 5, 4, 3};

A positive value means the frame executed slower than expected. A negative value means it executed faster.

You want to identify periods of stable performance.

An interval is considered stable if the difference between its maximum and minimum values does not exceed a given limit.

max(window)- min(window)<= limit

Your task is to count all nonempty contiguous subarrays that satisfy this condition.

Intervals can overlap. Two intervals with different starting or ending indices are counted separately.
Constraints
- 0 <= values.size() <= 200,000
- -10^9 <= values[i] <= 10^9
- 0 <= limit <= 2 × 10^9
*/

#ifndef STABLE_RANGES_HPP
#define STABLE_RANGES_HPP

#include <cstddef>
#include <deque>
#include <span>

namespace stable_ranges
{
/// Counts nonempty contiguous ranges whose maximum minus minimum is at most limit.
/// Both values and limit may use the full signed 32-bit range. Empty input or a
/// negative limit returns zero.
///
/// The result must fit in long long. For n elements, at most n * (n + 1) / 2
/// ranges qualify. This fits in a signed 64-bit result for all n up to 4,294,967,295.
/// At the tested size of 200,000 elements, the maximum count is 20,000,100,000.
[[nodiscard]] inline long long stable_ranges(const std::span<const int> values, int limit)
{
  if (limit < 0)
  {
    return 0;
  }

  std::deque<std::size_t> min_q;
  std::deque<std::size_t> max_q;
  std::size_t left = 0;
  long long total  = 0;

  for (std::size_t right = 0; right < values.size(); ++right)
  {
    // Keep indices in order of strictly increasing values. Newer ties expire later.
    while (!min_q.empty() && values[min_q.back()] >= values[right])
    {
      min_q.pop_back();
    }
    min_q.push_back(right);

    // Keep indices in order of strictly decreasing values.
    while (!max_q.empty() && values[max_q.back()] <= values[right])
    {
      max_q.pop_back();
    }
    max_q.push_back(right);

    // Widen before subtracting because the spread can exceed INT_MAX.
    while (static_cast<long long>(values[max_q.front()]) - values[min_q.front()] > limit)
    {
      if (min_q.front() == left)
      {
        min_q.pop_front();
      }
      if (max_q.front() == left)
      {
        max_q.pop_front();
      }
      ++left;
    }

    // left is the earliest valid start. Every suffix ending at right also qualifies.
    total += static_cast<long long>(right - left + 1);
  }
  return total;
}
} // namespace stable_ranges
#endif // STABLE_RANGES_HPP
