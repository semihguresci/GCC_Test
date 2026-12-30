/*
std::nth_element, median calculation, integer overflow, statistical analysis, automated regression detection.

You are given two sets of benchmark results.
- baseline contains execution times measured using the previous software version.
- current contains execution times measured using the new software version.
- percent specifies the minimum percentage increase considered a performance regression.
Each row represents repeated execution times for one benchmark, measured in microseconds.

Calculate the median execution time of each benchmark and return the zero-based indices of benchmarks whose median execution time increased by at least the specified percentage.

Return the indices in ascending order.
Constraints
- 0 ≤ baseline.size() = current.size() ≤ 100,000
- Each row contains an odd number of measurements.
- Rows may have different lengths.
- Total number of measurements across both matrices is at most 200,000.
- 1 ≤ runtime ≤ 10⁹
- 1 ≤ percent ≤ 100
*/

#ifndef SLOWER_TESTS_HPP
#define SLOWER_TESTS_HPP

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <span>
#include <stdexcept>
#include <vector>

namespace slower_tests
{
namespace detail
{
// Both selectors rearrange the caller's scratch buffer in place. The span adds no copy.
inline int get_median_sorted(std::span<int> values)
{
  std::sort(values.begin(), values.end());
  return values[values.size() / 2];
}

// For an odd row, nth_element puts the median at the middle index in average linear time.
// The order of the values on either side is irrelevant.
inline int get_median_nth(std::span<int> values)
{
  const auto middle = values.begin() + (std::ssize(values) / 2);
  std::nth_element(values.begin(), middle, values.end());
  return *middle;
}

template <typename Select>
std::vector<int> find_regressions(
  const std::vector<std::vector<int>>& baseline,
  const std::vector<std::vector<int>>& current,
  int percent,
  Select select)
{
  if (baseline.size() != current.size())
  {
    throw std::invalid_argument("Benchmark counts must match");
  }

  std::vector<int> result;

  std::vector<int> scratch;
  const auto median = [&](const std::vector<int>& row) {
    if (row.size() == 1)
    {
      return row.front();
    }

    scratch.assign(row.begin(), row.end());
    return select(scratch);
  };

  for (std::size_t i = 0; i < baseline.size(); ++i)
  {
    const long long before = median(baseline[i]);
    const long long after  = median(current[i]);

    if (after * 100 >= before * (100 + percent))
    {
      result.push_back(static_cast<int>(i));
    }
  }
  return result;
}
} // namespace detail

/// Reference implementation. Sorting both rows makes the two medians easy to verify.
inline std::vector<int> slower_tests_sorted(
  const std::vector<std::vector<int>>& baseline, const std::vector<std::vector<int>>& current, int percent)
{
  return detail::find_regressions(baseline, current, percent, detail::get_median_sorted);
}

/// This version computes both medians directly, which makes the comparison easy to follow.
/// It avoids a full sort, but still copies each row with more than one measurement.
inline std::vector<int> slower_tests_nth(
  const std::vector<std::vector<int>>& baseline, const std::vector<std::vector<int>>& current, int percent)
{
  return detail::find_regressions(baseline, current, percent, detail::get_median_nth);
}

/// Prefer this version when only the regression indices matter, especially for unequal row lengths.
/// Select the median of the shorter row and scan the longer row directly, preserving both inputs.
///
/// For 2k + 1 measurements, the median is the (k + 1)th smallest value. It is at least a cutoff
/// exactly when k + 1 or more values are at least that cutoff. The same rule holds for "at most".
/// For example, with a baseline median of 100 us and a 10% threshold, at least three of five
/// current measurements must reach 110 us. Values exactly at 110 us count.
///
/// Average time is O(N) for N total measurements. Scratch space is O(K), where K is the largest
/// of the shorter row lengths across all benchmark pairs. Output storage is separate.
inline std::vector<int> slower_tests_optimized(
  const std::vector<std::vector<int>>& baseline, const std::vector<std::vector<int>>& current, int percent)
{
  if (baseline.size() != current.size())
  {
    throw std::invalid_argument("Benchmark counts must match");
  }

  // This extra pass reads only row lengths. Reserving the largest required capacity up front
  // avoids repeated allocations when successive benchmarks have increasingly long rows.
  std::size_t max_width = 0;
  for (std::size_t i = 0; i < baseline.size(); ++i)
  {
    max_width = std::max(max_width, std::min(baseline[i].size(), current[i].size()));
  }

  std::vector<int> scratch;
  if (max_width > 1)
  {
    scratch.reserve(max_width);
  }
  // A single measurement is already the median. If every pair has a singleton, scratch stays empty.
  const auto median = [&scratch](const std::vector<int>& row) {
    if (row.size() == 1)
    {
      return row.front();
    }
    scratch.assign(row.begin(), row.end());
    return detail::get_median_nth(scratch);
  };

  // Cross-multiply to keep fractional thresholds exact. The largest product is 200 * 10^9,
  // so use 64-bit arithmetic from the first multiplication.
  const long long factor = 100LL + percent;
  std::vector<int> result;
  for (std::size_t i = 0; i < baseline.size(); ++i)
  {
    const auto& before = baseline[i];
    const auto& after  = current[i];

    // A regression requires 100 * median(after) >= factor * median(before).
    if (before.size() <= after.size())
    {
      // Count current times at or above the required increase over the baseline median.
      const auto cutoff = factor * median(before);
      const auto hits   = std::ranges::count_if(after, [cutoff](int time) {
        return 100LL * time >= cutoff;
      });
      // For 2k + 1 samples, size / 2 gives k. Skip this benchmark unless at least k + 1 samples qualify.
      if (hits <= std::ssize(after) / 2)
      {
        continue;
      }
    }
    else
    {
      // The current median sets an upper bound on the baseline. Rearranging the same inequality
      // gives factor * baseline_time <= 100 * median(after). Count baseline times at or below that bound.
      const auto cutoff = 100LL * median(after);
      const auto hits   = std::ranges::count_if(before, [factor, cutoff](int time) {
        return factor * time <= cutoff;
      });
      if (hits <= std::ssize(before) / 2)
      {
        continue;
      }
    }

    // No matches means no output allocation. On the first match, reserve room for every remaining
    // index to avoid further growth, at the cost of unused capacity when regressions are sparse.
    if (result.empty())
    {
      result.reserve(baseline.size() - i);
    }
    result.push_back(static_cast<int>(i));
  }
  return result;
}
} // namespace slower_tests

#endif // SLOWER_TESTS_HPP
