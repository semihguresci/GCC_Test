/*
Imagine you are developing a GPU memory profiler.

Memory is divided into aligned blocks, each containing 128 bytes.

You receive two arrays.
- starts[i] represents the starting memory address of a read operation.
- lengths[i] represents how many consecutive bytes are read.
Your task is to calculate how many distinct memory blocks are accessed across all read operations.

If multiple operations access the same block, count it only once.
Constraints
- 0 <= n <= 200,000
- 0 <= starts[i] <= 10^15
- 1 <= lengths[i] <= 128
*/

#ifndef TOUCHED_BLOCKS_HPP
#define TOUCHED_BLOCKS_HPP

#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <unordered_set>
#include <vector>

namespace touched_blocks
{
namespace detail
{
template <typename Blocks>
void collect_blocks(std::span<const long long> starts, std::span<const int> lengths, Blocks& blocks)
{
  if (starts.size() != lengths.size())
  {
    throw std::invalid_argument("Input sizes must match");
  }

  // Each read is at most one block long, so it can cross at most one boundary.
  // Reserve room for two IDs per read, even when every read crosses a boundary.
  constexpr long long BLOCK_SIZE = 128;
  blocks.reserve(2 * starts.size());

  for (std::size_t i = 0; i < starts.size(); ++i)
  {
    // Integer division maps a byte address to its aligned block ID.
    // The range ends at start + length (exclusive). For example, a 128-byte
    // read at address 0 ends on byte 127 and touches only block 0.
    const long long first = starts[i] / BLOCK_SIZE;
    const long long last  = (starts[i] + lengths[i] - 1) / BLOCK_SIZE;

    // Insert at end() to append to the vector or provide a hint to the hash set.
    // A read contained in one block contributes its ID only once.
    blocks.insert(blocks.end(), first);
    if (first != last)
    {
      blocks.insert(blocks.end(), last);
    }
  }
}
} // namespace detail

// The hash set counts each ID once, even across overlapping reads. Expected O(n) time.
// Reserving buckets avoids rehashing, but each distinct ID can still require a node allocation.
[[nodiscard]] inline long long touched_blocks(std::span<const long long> starts, std::span<const int> lengths)
{
  std::unordered_set<long long> blocks;
  detail::collect_blocks(starts, lengths, blocks);
  return static_cast<long long>(blocks.size());
}

// Sorting trades O(n log n) time for contiguous storage without per-ID allocations.
[[nodiscard]] inline long long touched_blocks_sorted(std::span<const long long> starts, std::span<const int> lengths)
{
  std::vector<long long> blocks;
  detail::collect_blocks(starts, lengths, blocks);
  std::sort(blocks.begin(), blocks.end());

  // Sorting groups equal IDs. std::unique keeps one ID per group at the front
  // and returns the end of that prefix. Its length is the answer, so we can skip erase().
  const auto unique_end = std::unique(blocks.begin(), blocks.end());
  return static_cast<long long>(unique_end - blocks.begin());
}
} // namespace touched_blocks
#endif // TOUCHED_BLOCKS_HPP
