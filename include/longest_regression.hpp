/*
You are analyzing the performance of consecutive GPU driver builds.

Each build is classified as follows.
- 0 — Normal performance.
- 1 — Performance regression.
You suspect that a single regression caused exactly one contiguous sequence of slow builds.
However, some benchmark measurements may be inaccurate.

You can change at most k classifications.

After the corrections, all slow builds must form exactly one nonempty contiguous sequence.

Return the maximum possible length of that sequence. Return 0 if no valid sequence exists.

Constraints
- 1 <= status.size() <= 200,000
- status[i] ∈ {0, 1}
- 0 <= k <= status.size()
*/

#ifndef LONGEST_REGRESSION_HPP
#define LONGEST_REGRESSION_HPP

#include <algorithm>
#include <span>
#include <vector>

namespace longest_regression
{
[[nodiscard]] inline int longest_regression(std::span<const int> status, int k)
{
  const int n = static_cast<int>(status.size());
  // prefix[i] is the number of ones minus zeros in status[0, i).
  std::vector<int> prefix(n + 1, 0);
  std::vector<int> starts;
  starts.reserve(status.size());

  int total_ones = 0;

  for (int i = 0; i < n; ++i)
  {
    // An earlier start with an equal or smaller prefix gives a longer run
    // for the same endpoint at no extra cost. Keep only new prefix minima.
    if (starts.empty() || prefix[i] < prefix[starts.back()])
    {
      starts.push_back(i);
    }

    total_ones += status[i];

    prefix[i + 1] = prefix[i] + (status[i] ? 1 : -1);
  }

  // To leave exactly [left, right) slow, flip the zeros inside and the ones outside.
  // edits = total_ones - (prefix[right] - prefix[left]), so the difference must be >= total_ones - k.
  const int required = total_ones - k;
  int best           = 0;

  // Scan backward so each start's first valid endpoint gives its longest run.
  // Each start is pushed and popped at most once, so both passes together take O(n) time.
  // Since left >= 0, no remaining run can beat best once right <= best.
  for (int right = n; right > best && !starts.empty(); --right)
  {
    while (!starts.empty())
    {
      const int left = starts.back();

      // This start cannot form a nonempty run with any remaining endpoint.
      if (left >= right)
      {
        starts.pop_back();
        continue;
      }

      if (prefix[right] - prefix[left] < required)
      {
        // The top has the smallest prefix. If it fails, all remaining starts fail for this endpoint.
        break;
      }

      best = std::max(best, right - left);
      starts.pop_back();
    }
  }
  return best;
}
} // namespace longest_regression
#endif //LONGEST_REGRESSION_HPP
