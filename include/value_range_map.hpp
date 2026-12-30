#ifndef VALUE_RANGE_MAP_HPP
#define VALUE_RANGE_MAP_HPP

#include <algorithm>
#include <exception>
#include <map>
#include <string>
#include <tuple>
#include <vector>

class ValueRangeMap
{
private:
  std::map<int, std::pair<int, std::string>> ranges_;
  void merge_with_neighbors(std::map<int, std::pair<int, std::string>>::iterator it)
  {
    if (it == ranges_.end())
    {
      return;
    }

    const auto current_value = it->second.second;
    auto start_pos           = it->first;
    auto end_pos             = it->second.first;

    // merge backwards
    if (it != ranges_.begin())
    {
      auto prev = std::prev(it);
      // if previous  range has the same value or touches or overlaps
      if (prev->second.second == current_value && prev->second.first + 1 >= start_pos)
      {
        // merge them
        start_pos = prev->first;
        end_pos   = std::max(prev->second.first, end_pos);

        // erase booth intervals
        it = ranges_.erase(it);
        ranges_.erase(prev);

        it = ranges_.insert({start_pos, {end_pos, current_value}}).first;
      }
    }
    // merge forward
    auto next = std::next(it);
    if ((next != ranges_.end()) && (next->second.second == current_value && it->second.first + 1 >= next->first))

    {
      // merge them
      int new_start = it->first;
      int new_end   = std::max(it->second.first, next->second.first);

      ranges_.erase(it);
      ranges_.erase(next);

      it = ranges_.insert({new_start, {new_end, current_value}}).first;
    }
  }

public:
  void add(int start, int end, const std::string& value)
  {
    if (start >= end)
    {
      throw std::invalid_argument("Invalid range: start must be <= end");
    }

    auto it = ranges_.lower_bound(start);
    if (it != ranges_.begin())
    {
      auto prev = std::prev(it);
      if (prev->second.first >= start - 1)
      {
        it = prev;
      }
    }
    std::vector<std::tuple<int, int, std::string>> to_add;

    while (it != ranges_.end() && it->first <= end + 1)
    {
      int existing_start         = it->first;
      int existing_end           = it->second.first;
      std::string existing_value = it->second.second;

      if (existing_end >= start && existing_start <= end)
      {
        if (existing_start < start)
        {
          to_add.emplace_back(existing_start, start - 1, existing_value);
        }
        if (existing_end > end)
        {
          to_add.emplace_back(end + 1, existing_end, existing_value);
        }

        it = ranges_.erase(it);
      }
      else
      {
        ++it;
      }
    }

    auto inserted_it = ranges_.insert({start, {end, value}}).first;

    for (auto& info : to_add)
    {
      auto s     = std::get<0>(info);
      auto e     = std::get<1>(info);
      auto v     = std::get<2>(info);
      ranges_[s] = {e, v};
    }
    merge_with_neighbors(inserted_it);

    inserted_it = ranges_.lower_bound(start);

    if ((inserted_it == ranges_.end() || inserted_it->first != start) && (inserted_it != ranges_.begin()))

    {
      --inserted_it;
    }

    if (inserted_it != ranges_.end())
    {
      merge_with_neighbors(inserted_it);
    }
  }

  // Removes coverage in the interval [start, end].
  void remove(int start, int end)
  {
    if (start >= end)
    {
      throw std::invalid_argument("Invalid range: start must be <= end");
    }

    // Find the first interval that might overlap [start, end].
    // Move back one interval if necessary, to catch partial overlaps.
    auto it = ranges_.lower_bound(start);
    if (it != ranges_.begin())
    {
      auto prev = std::prev(it);
      if (prev->second.first >= start)
      {
        it = prev;
      }
    }

    std::vector<std::tuple<int, int, std::string>> leftover;

    while (it != ranges_.end() && it->first <= end)
    {
      int existing_start         = it->first;
      int existing_end           = it->second.first;
      std::string existing_value = it->second.second;

      if (existing_end < start)
      {
        ++it;
        continue;
      }
      if (existing_start > end)
      {
        break;
      }

      it = ranges_.erase(it);

      if (existing_start < start)
      {
        int leftover_start = existing_start;
        int leftover_end   = start - 1;
        if (leftover_start <= leftover_end)
        {
          leftover.emplace_back(leftover_start, leftover_end, existing_value);
        }
      }

      if (existing_end > end)
      {
        int leftover_start = end + 1;
        int leftover_end   = existing_end;
        if (leftover_start <= leftover_end)
        {
          leftover.emplace_back(leftover_start, leftover_end, existing_value);
        }
      }
    }

    for (auto& info : leftover)
    {
      int s         = std::get<0>(info);
      int e         = std::get<1>(info);
      std::string v = std::get<2>(info);
      ranges_[s]    = {e, v};
    }
  }

  void update(int start, int end, const std::string& value)
  {
    if (start >= end)
    {
      throw std::invalid_argument("Invalid range: start must be <= end");
    }

    add(start, end, value);
  }

  auto query(int point) -> std::string
  {
    auto it = ranges_.upper_bound(point);
    if (it != ranges_.begin())
    {
      --it;
      if (it->second.first >= point)
      {
        return it->second.second;
      }
    }
    return "";
  }

  auto query_range(int start, int end) -> std::pair<bool, std::string>
  {
    if (start >= end)
    {
      throw std::invalid_argument("Invalid range: start must be <= end");
    }

    auto it = ranges_.upper_bound(end);
    if (it == ranges_.begin())
    {
      return {false, ""};
    }
    --it;

    if (it->first <= start && it->second.first >= end)
    {
      return {true, it->second.second};
    }
    return {false, ""};
  }

  auto get_ranges() const -> std::vector<std::tuple<int, int, std::string>>
  {
    std::vector<std::tuple<int, int, std::string>> range_list;
    range_list.reserve(ranges_.size());
    for (auto& entry : ranges_)
    {
      range_list.emplace_back(entry.first, entry.second.first, entry.second.second);
    }
    return range_list;
  }

  bool operator==(const ValueRangeMap& other) const
  {
    return this->get_ranges() == other.get_ranges();
  }
};

#endif // VALUE_RANGE_MAP_HPP
