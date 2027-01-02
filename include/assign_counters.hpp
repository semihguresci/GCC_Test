/*
Priority queues, min-heaps, resource scheduling, event-driven simulation
Imagine a supermarket with k checkout counters numbered from 0 to k - 1.

Initially, all counters are available.

Customers form a single queue and are served according to the following rules.
1. Customers are processed in arrival order.
2. Customers arriving simultaneously are processed in input order.
3. If multiple counters are available, the customer selects the lowest-numbered available counter.
4. If all counters are busy, the customer waits until a counter becomes available.
5. A counter becomes available immediately when its current checkout finishes.
You are given three inputs.
- arrivals[i] — Arrival time of customer i.
- durations[i] — Time required to serve customer i.
- k — Number of checkout counters.
Your task is to return an array containing the counter assigned to each customer.

Constraints
- 0 <= n <= 200,000
- 1 <= k <= 200,000
- 0 <= arrivals[i] <= 10^15
- 1 <= durations[i] <= 10^9
- Arrival times are sorted in nondecreasing order.
*/
#ifndef ASSIGN_COUNTERS_HPP
#define ASSIGN_COUNTERS_HPP

#include <algorithm>
#include <cstddef>
#include <functional>
#include <numeric>
#include <queue>
#include <span>
#include <utility>
#include <vector>

namespace assign_counters
{
[[nodiscard]] inline std::vector<int>
assign_counters(std::span<const long long> arrivals, std::span<const int> durations, int k)
{
  if (k <= 0 || arrivals.empty() || arrivals.size() != durations.size())
  {
    return {};
  }

  // Before any of the n assignments, at most n - 1 counters can be busy.
  // If k exceeds n, a counter among the first n IDs is always available.
  const int limit = std::min(k, static_cast<int>(arrivals.size()));

  std::vector<int> ids(limit);
  std::iota(ids.begin(), ids.end(), 0);

  // Between assignments each tracked ID belongs to exactly one heap.
  // The smallest available ID wins, regardless of when it became free.
  std::priority_queue<int, std::vector<int>, std::greater<>> free_ids(std::greater<>{}, std::move(ids));

  // Busy counters sort by finish time, then ID. Reserve room for all
  // tracked counters so the heap never needs to grow during scheduling.
  using Finish = std::pair<long long, int>;
  std::vector<Finish> storage;
  storage.reserve(limit);
  std::priority_queue<Finish, std::vector<Finish>, std::greater<>> busy(std::greater<>{}, std::move(storage));

  std::vector<int> assigned;
  assigned.reserve(arrivals.size());

  long long now = 0;

  for (std::size_t i = 0; i < arrivals.size(); ++i)
  {
    // A queued customer cannot start before the preceding customer.
    now = std::max(now, arrivals[i]);

    // If all counters are in the busy heap, wait only if the earliest finish is still ahead.
    if (free_ids.empty())
    {
      now = std::max(now, busy.top().first);
    }

    // Release every counter that has finished, including ties at the start time,
    // before selecting the lowest ID.
    while (!busy.empty() && busy.top().first <= now)
    {
      free_ids.push(busy.top().second);
      busy.pop();
    }

    const int id = free_ids.top();
    free_ids.pop();
    assigned.push_back(id);

    // Waiting time does not count toward the service duration.
    busy.emplace(now + durations[i], id);
  }
  return assigned;
}
} // namespace assign_counters
#endif // ASSIGN_COUNTERS_HPP
