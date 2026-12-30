/*
Sliding window, order statistics, std::multiset, balanced trees, performance analysis.

This is particularly relevant to the Workstation Performance position because evaluating application performance requires understanding frame-time distributions, variability and occasional slow frames.
A benchmark records a sequence of frame execution times in microseconds.

Given an integer array frameUs and a window size w, calculate the 95th percentile (P95) of every contiguous window containing exactly w frames.

Use the nearest-rank definition. Count duplicate values separately and do not interpolate.
Constraints
- 1 ≤ frameUs.size() ≤ 200,000
- 1 ≤ w ≤ frameUs.size()
- 1 ≤ frameUs[i] ≤ 10⁹
*/
#ifndef ROLLING_P95_HPP
#define ROLLING_P95_HPP

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <set>
#include <vector>

namespace rolling_p95
{
// All implementations return one P95 per complete window, in input order.
// A nonpositive width or a width larger than the input gives no windows.

namespace detail
{
// One-based nearest rank: ceil(0.95 * width) = width - floor(width / 20).
// This avoids floating-point rounding and multiplication overflow.
constexpr std::size_t p95_rank(std::size_t width)
{
  return width - (width / 20);
}

// Both selection algorithms rearrange the scratch window, leaving frame_us intact.
template <typename Select>
std::vector<int> select_per_window(const std::vector<int>& frame_us, int w, Select select)
{
  if (w <= 0 || static_cast<std::size_t>(w) > frame_us.size())
  {
    return {};
  }
  const auto width  = static_cast<std::size_t>(w);
  const auto offset = static_cast<std::ptrdiff_t>(p95_rank(width) - 1);
  std::vector<int> result;
  result.reserve(frame_us.size() - width + 1);

  std::vector<int> window;
  window.reserve(width);
  const auto last_start = frame_us.end() - w;
  for (auto first = frame_us.begin(); first <= last_start; ++first)
  {
    window.assign(first, first + w);
    const auto nth = window.begin() + offset;
    select(window.begin(), nth, window.end());
    result.push_back(*nth);
  }
  return result;
}
} // namespace detail

inline std::vector<int> rolling_p95_brute_force(const std::vector<int>& frame_us, int w)
{
  return detail::select_per_window(frame_us, w, [](auto first, auto, auto last) {
    std::sort(first, last);
  });
}

inline std::vector<int> rolling_p95_nth_element(const std::vector<int>& frame_us, int w)
{
  // Only the value at the target rank is needed. Selection takes linear
  // time on average per window. Neither side needs to be sorted.
  return detail::select_per_window(frame_us, w, [](auto first, auto nth, auto last) {
    std::nth_element(first, nth, last);
  });
}

inline std::vector<int> rolling_p95_multiset(const std::vector<int>& frame_us, int w)
{
  if (w <= 0 || static_cast<std::size_t>(w) > frame_us.size())
  {
    return {};
  }
  const auto width = static_cast<std::size_t>(w);
  const auto rank  = detail::p95_rank(width);

  // In a complete window, lower holds the rank smallest values, including
  // duplicates. Its largest element is the P95. The rest belong to upper.
  std::multiset<int> lower;
  std::multiset<int> upper;
  std::vector<int> result;
  result.reserve(frame_us.size() - width + 1);

  for (std::size_t i = 0; i < frame_us.size(); ++i)
  {
    lower.insert(frame_us[i]);
    if (lower.size() > rank)
    {
      upper.insert(lower.extract(std::prev(lower.end())));
    }

    if (i >= width)
    {
      const int outgoing = frame_us[i - width];
      // Equal values can straddle the boundary. Erase just one copy.
      const auto it = lower.find(outgoing);
      if (it != lower.end())
      {
        lower.erase(it);
        // Inserting before eviction guarantees a spare element in
        // upper, even when rank == width (windows smaller than 20).
        lower.insert(upper.extract(upper.begin()));
      }
      else
      {
        upper.erase(upper.find(outgoing));
      }
    }

    if (i + 1 >= width)
    {
      result.push_back(*lower.rbegin());
    }
  }
  return result;
}
} // namespace rolling_p95
#endif // ROLLING_P95_HPP
