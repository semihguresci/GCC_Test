/*
Sweep line algorithm, sorting, intervals, STL containers, performance profiling.
A performance profiler records CPU and GPU execution intervals in microseconds.

The intervals are unsorted and may overlap or contain duplicates. Each interval [start, end) includes its starting timestamp and excludes its ending timestamp.

Calculate the total duration during which:
1. Only the CPU is active.
2. Only the GPU is active.
3. Both CPU and GPU are active simultaneously.
Ignore periods when both devices are idle.
Constraints
- 0 ≤ cpu.size() + gpu.size() ≤ 200,000
- 0 ≤ start < end ≤ 10¹⁵
- Overlapping intervals on the same device must be counted only once.
- CPU and GPU timestamps use the same clock.
*/

#ifndef TRACE_TIMES_HPP
#define TRACE_TIMES_HPP

#include <algorithm>
#include <array>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace trace_times
{
using Intervals = std::vector<std::array<long long, 2>>;

namespace detail
{
struct Delta
{
  long long cpu = 0;
  long long gpu = 0;
};

inline void add_duration(long long& total, unsigned long long duration)
{
  const auto remaining = std::numeric_limits<long long>::max() - total;
  if (std::cmp_greater(duration, remaining))
  {
    throw std::overflow_error("Trace duration exceeds long long");
  }
  total += static_cast<long long>(duration);
}

// Both event containers yield (timestamp, change) in chronological order.
template <typename Events>
std::vector<long long> sweep(const Events& events)
{
  Delta active;
  long long previous = 0;
  long long cpu_only = 0;
  long long gpu_only = 0;
  long long both     = 0;

  for (const auto& [time, change] : events)
  {
    // The old counts describe [previous, time). Ties have zero duration,
    // so the order of changes at the same timestamp is immaterial.
    if (time != previous && (active.cpu > 0 || active.gpu > 0))
    {
      // Unsigned subtraction represents even the full signed timestamp span.
      const auto duration = static_cast<unsigned long long>(time) - static_cast<unsigned long long>(previous);
      if (active.cpu > 0 && active.gpu > 0)
      {
        add_duration(both, duration);
      }
      else if (active.cpu > 0)
      {
        add_duration(cpu_only, duration);
      }
      else
      {
        add_duration(gpu_only, duration);
      }
    }

    active.cpu += change.cpu;
    active.gpu += change.gpu;
    previous = time;
  }
  return {cpu_only, gpu_only, both};
}

inline void validate(long long start, long long end)
{
  if (end < start)
  {
    throw std::invalid_argument("Trace interval ends before it starts");
  }
}
} // namespace detail

// Both versions accept unsorted half-open intervals [start, end) and return
// {CPU only, GPU only, both}. Overlaps on the same device count only once.
// Throws std::invalid_argument for reversed intervals and std::overflow_error
// if any of the three totals cannot be represented as a long long.

// Aggregate changes at each distinct timestamp before sweeping.
inline std::vector<long long> trace_times(const Intervals& cpu, const Intervals& gpu)
{
  std::map<long long, detail::Delta> events;
  for (const auto& [start, end] : cpu)
  {
    detail::validate(start, end);
    ++events[start].cpu;
    --events[end].cpu;
  }
  for (const auto& [start, end] : gpu)
  {
    detail::validate(start, end);
    ++events[start].gpu;
    --events[end].gpu;
  }
  return detail::sweep(events);
}

// Store endpoints contiguously, then sort once instead of allocating tree nodes.
inline std::vector<long long> trace_times_sorted(const Intervals& cpu, const Intervals& gpu)
{
  using Event = std::pair<long long, detail::Delta>;
  std::vector<Event> events;
  events.reserve(2 * (cpu.size() + gpu.size()));
  for (const auto& [start, end] : cpu)
  {
    detail::validate(start, end);
    if (start == end)
    {
      continue;
    }
    events.push_back({start, {1, 0}});
    events.push_back({end, {-1, 0}});
  }
  for (const auto& [start, end] : gpu)
  {
    detail::validate(start, end);
    if (start == end)
    {
      continue;
    }
    events.push_back({start, {0, 1}});
    events.push_back({end, {0, -1}});
  }
  std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) {
    return a.first < b.first;
  });
  return detail::sweep(events);
}
} // namespace trace_times
#endif // TRACE_TIMES_HPP
