#ifndef GREEDY_ALGORITHM_HPP
#define GREEDY_ALGORITHM_HPP

#include <algorithm>
#include <functional>
#include <queue>
#include <ranges>
#include <stdexcept>
#include <utility>
#include <vector>

struct TimeInterval
{
  int start;
  int end;
};

inline auto min_meeting_room(std::vector<TimeInterval>& intervals) -> int
{
  if (intervals.empty())
  {
    return 0;
  }

  std::ranges::sort(intervals, [](const TimeInterval& a, const TimeInterval& b) {
    return a.start < b.start;
  });

  std::priority_queue<int, std::vector<int>, std::greater<>> min_heap;
  if (!intervals.empty())
  {
    min_heap.push(intervals[0].end);
  }

  for (size_t i = 1; i < intervals.size(); ++i)
  {
    int start = intervals[i].start;
    int end   = intervals[i].end;
    if (start >= min_heap.top())
    {
      min_heap.pop();
    }
    min_heap.push(end);
  }

  if (!std::in_range<int>(min_heap.size()))
  {
    throw std::overflow_error("Meeting room count exceeds int range");
  }
  return static_cast<int>(min_heap.size());
}

#endif // GREEDY_ALGORITHM_HPP
