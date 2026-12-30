#ifndef SEGMENT_MAP_HPP
#define SEGMENT_MAP_HPP

#include <map>

template <typename KeyType, typename ValueType>
class SegmentMap
{
public:
  ValueType default_value;
  std::map<KeyType, ValueType> segment_map;
  explicit SegmentMap(const ValueType& val)
      : default_value(val)
  {}

  void add(const KeyType& begin, const KeyType& end, const ValueType& value)
  {
    if (!(begin < end))
    {
      return;
    }

    auto it_low = segment_map.lower_bound(begin);
    auto it_up  = segment_map.lower_bound(end);

    auto get_value_at = [&](const KeyType& key) -> ValueType {
      auto it = segment_map.lower_bound(key);
      return (it != segment_map.begin()) ? std::prev(it)->second : default_value;
    };

    auto val_before = get_value_at(begin);
    auto val_after  = get_value_at(end);

    segment_map.erase(it_low, it_up);

    auto insert_or_merge = [&](const KeyType& key, const ValueType& val_to_insert) {
      auto it_insert = segment_map.emplace_hint(segment_map.lower_bound(key), key, val_to_insert);
      if (it_insert != segment_map.begin() && std::prev(it_insert)->second == val_to_insert)
      {
        segment_map.erase(it_insert);
      }
    };

    if (val_before != value)
    {
      insert_or_merge(begin, value);
    }

    if (val_after != value)
    {
      insert_or_merge(end, val_after);
    }

    if (!segment_map.empty() && segment_map.begin()->second == default_value)
    {
      segment_map.erase(segment_map.begin());
    }
  }

  const ValueType& operator[](const KeyType& key) const
  {
    auto it = segment_map.upper_bound(key);
    if (it == segment_map.begin())
    {
      return default_value;
    }

    return std::prev(it)->second;
  }
};

#endif // SEGMENT_MAP_HPP
