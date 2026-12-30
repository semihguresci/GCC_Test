#ifndef MOS_ALGORITHM_HPP
#define MOS_ALGORITHM_HPP

#include <algorithm>
#include <cmath>
#include <execution>
#include <span>
#include <stdexcept>
#include <unordered_map>
#include <utility>
#include <vector>

struct MosQuery
{
  int l, r;
};

class MosAlgorithm
{
public:
  auto process(std::span<const int> arr, std::span<MosQuery> queries) -> std::vector<int>
  {
    const auto n = arr.size();

    if (n == 0)
    {
      return std::vector<int>(queries.size(), 0);
    }

    std::size_t block_size = static_cast<std::size_t>(std::sqrt(n));

    for (const auto& query : queries)
    {
      if (query.l < 0 || query.l > query.r || std::cmp_greater_equal(query.r, n))
      {
        throw std::out_of_range("Query range is out of bounds or invalid.");
      }
    }

    auto compare = [&](const MosQuery& a, const MosQuery& b) {
      if (a.l / block_size != b.l / block_size)
      {
        return a.l / block_size < b.l / block_size;
      }
      return a.r < b.r;
    };

    std::sort(std::execution::par, queries.begin(), queries.end(), compare);

    std::size_t c_l            = 0;
    std::size_t c_r            = 0;
    std::size_t distinct_count = 0;
    std::unordered_map<int, std::size_t> freq;
    freq.reserve(n);

    auto add = [&](int x) {
      if (++freq[x] == 1)
      {
        distinct_count++;
      }
    };

    auto remove = [&](int x) {
      if (--freq[x] == 0)
      {
        distinct_count--;
      }
    };

    add(arr[c_r]);
    std::vector<int> result(queries.size());
    for (std::size_t i = 0; i < queries.size(); ++i)
    {
      const auto left  = static_cast<std::size_t>(queries[i].l);
      const auto right = static_cast<std::size_t>(queries[i].r);
      // Expand before shrinking so disjoint queries never remove unseen values.
      while (c_l > left)
      {
        add(arr[--c_l]);
      }
      while (c_r < right)
      {
        add(arr[++c_r]);
      }
      while (c_l < left)
      {
        remove(arr[c_l++]);
      }
      while (c_r > right)
      {
        remove(arr[c_r--]);
      }
      if (!std::in_range<int>(distinct_count))
      {
        throw std::overflow_error("Distinct value count exceeds int range");
      }
      result[i] = static_cast<int>(distinct_count);
    }
    return result;
  }
};

#endif // !MOS_ALGORITHM_HPP
