#ifndef RANGE_MAP_HPP
#define RANGE_MAP_HPP

#include <algorithm>
#include <map>
#include <stdexcept>
#include <vector>

class RangeMap
{
private:
  std::map<int, int> ranges_; // key start of the range, value end of the range

public:
  auto add_range(int start, int end) -> void
  {
    if (start > end)
    {
      throw std::invalid_argument("Invalid range: start must be less than end");
    }

    // Find the first interval that could overlap or be adjacent:
    // lower_bound(start) -> first entry with key >= start
    // but we step back if there's an interval that might extend into [start,
    // end].
    auto it = ranges_.lower_bound(start);
    if (it != ranges_.begin())
    {
      auto prev = std::prev(it);
      // If the previous interval's end is at least start-1, they might merge.
      if (prev->second >= start - 1)
      {
        it = prev;
      }
    }

    int new_start = start;
    int new_end   = end;

    // Merge all intervals that overlap or are adjacent ([start..end] touches
    // [it->first..it->second])
    while (it != ranges_.end() && it->first <= new_end + 1)
    {
      // If this interval starts after new_start, we can unify:
      new_start = std::min(new_start, it->first);
      new_end   = std::max(new_end, it->second);
      it        = ranges_.erase(it);
    }

    // Finally, insert the merged interval
    ranges_[new_start] = new_end;
  }

  auto remove_range(int start, int end) -> void
  {
    if (start >= end)
    {
      throw std::invalid_argument("Invalid range: start must be less than end");
    }

    // Find the first interval that could overlap with [start, end].
    // lower_bound(start) returns the first interval with key >= start;
    // but we step back one interval if possible, because
    // an interval that starts before 'start' might still overlap.
    auto it = ranges_.lower_bound(start);
    if (it != ranges_.begin())
    {
      --it;
      // If this interval is strictly to the left (ends before start), move on
      if (it->second < start)
      {
        ++it;
      }
    }

    // Now process all intervals that overlap [start, end].
    while (it != ranges_.end() && it->first < end)
    {
      // If there's no overlap, move on
      if (it->second <= start)
      {
        ++it;
        continue;
      }

      // Save the old interval's boundaries
      int old_start = it->first;
      int old_end   = it->second;

      // Erase the old interval from the map
      it = ranges_.erase(it);

      // If there's a left portion that remains after removal
      // (i.e., [old_start, start]), store it:
      if (old_start < start)
      {
        ranges_[old_start] = std::min(old_end, start);
      }

      // If there's a right portion that remains after removal
      // (i.e., [end, old_end]), store it:
      if (old_end > end)
      {
        ranges_[end] = old_end;
      }

      // At this point, it points to the next interval after
      // we erased the old one, so the loop continues.
    }
  }

  auto query_range(int start, int end) -> bool
  {
    if (start > end)
    {
      throw std::invalid_argument("Invalid range: start must be less than end");
    }
    // Find the first interval whose 'start' is >= 'start'.
    // (lower_bound(start) gives the first element with a key that
    // is not less than 'start'.)
    auto it = ranges_.lower_bound(start);
    // If possible, move one interval back, because an interval that begins
    // before 'start' might still fully cover [start, end].
    if (it != ranges_.begin())
    {
      --it;
      // Now 'it' might point to an interval that starts before 'start'.
      // We check if that interval covers [start, end].

      // Condition for coverage:
      // - it->first <= start
      // - it->second >= end
      if (it->second >= end && it->first <= start)
      {
        return true;
      }
    }
    return false;
  }

  auto get_ranges() -> std::vector<std::pair<int, int>>
  {
    std::vector<std::pair<int, int>> range_list;
    range_list.reserve(ranges_.size());
    for (const auto& [start, end] : ranges_)
    {
      range_list.emplace_back(start, end);
    }
    return range_list;
  }

  bool operator==(RangeMap& other)
  {
    return this->get_ranges() == other.get_ranges();
  }
};

#endif // RANGE_MAP_HPP
