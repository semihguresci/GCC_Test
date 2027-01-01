#include <array>
#include <cstddef>
#include <random>
#include <set>
#include <span>
#include <stdexcept>
#include <vector>

#include "gtest_common.hpp"
#include "touched_blocks.hpp"

namespace
{
void check_blocks(std::span<const long long> starts, std::span<const int> lengths, long long expected)
{
  EXPECT_EQ(touched_blocks::touched_blocks(starts, lengths), expected);
  EXPECT_EQ(touched_blocks::touched_blocks_sorted(starts, lengths), expected);
}

TEST(TouchedBlocks, EmptyTrace)
{
  check_blocks({}, {}, 0);
}

TEST(TouchedBlocks, RejectsMismatchedInputSizes)
{
  constexpr std::array STARTS{127LL};
  constexpr std::array LENGTHS{2};
  for (auto count : {touched_blocks::touched_blocks, touched_blocks::touched_blocks_sorted})
  {
    EXPECT_THROW((void) count(STARTS, {}), std::invalid_argument);
    EXPECT_THROW((void) count({}, LENGTHS), std::invalid_argument);
  }
}

TEST(TouchedBlocks, LastByteOfBlockAndFirstByteOfNextBlock)
{
  std::array starts{127LL};
  std::array lengths{1};
  check_blocks(starts, lengths, 1);

  lengths[0] = 2;
  check_blocks(starts, lengths, 2);
}

TEST(TouchedBlocks, FullBlockReadDependsOnAlignment)
{
  std::array starts{128LL};
  std::array lengths{128};
  check_blocks(starts, lengths, 1);

  starts[0] = 129;
  check_blocks(starts, lengths, 2);
}

TEST(TouchedBlocks, EveryByteOffsetAndLegalLength)
{
  for (int offset = 0; offset < 128; ++offset)
  {
    SCOPED_TRACE(offset);
    std::array starts{256LL + offset};
    for (int length = 1; length <= 128; ++length)
    {
      std::array lengths{length};
      const int bytes_remaining = 128 - offset;
      SCOPED_TRACE(length);
      check_blocks(starts, lengths, length <= bytes_remaining ? 1 : 2);
    }
  }
}

TEST(TouchedBlocks, RepeatedAndDisjointBytesInOneBlock)
{
  std::array starts{127LL, 0LL, 42LL, 42LL, 64LL};
  std::array lengths{1, 1, 4, 4, 32};
  check_blocks(starts, lengths, 1);
}

TEST(TouchedBlocks, UnsortedCrossingsShareTheMiddleBlock)
{
  // Reads at 255 and 127 touch {1, 2} and {0, 1}. The last two reads add no new blocks.
  std::array starts{255LL, 127LL, 128LL, 255LL};
  std::array lengths{2, 2, 128, 2};
  check_blocks(starts, lengths, 3);
}

TEST(TouchedBlocks, DistinctBlockIdsWithIdenticalLow32Bits)
{
  // The two block IDs differ by 2^32, so narrowing them to 32 bits would merge them.
  std::array starts{0LL, static_cast<long long>(1ULL << 39U)};
  std::array lengths{1, 1};
  check_blocks(starts, lengths, 2);
}

TEST(TouchedBlocks, MaximumStartAndLength)
{
  constexpr long long MAX_START = 1'000'000'000'000'000LL;
  // MAX_START is aligned. The preceding read crosses into its block.
  std::array starts{MAX_START, MAX_START - 1, 0LL};
  std::array lengths{128, 128, 1};
  check_blocks(starts, lengths, 3);
}

TEST(TouchedBlocks, CountsOnlyTheSelectedSubspans)
{
  constexpr std::array STARTS{0LL, 383LL, 384LL, 1024LL};
  constexpr std::array LENGTHS{1, 2, 1, 128};
  check_blocks(std::span{STARTS}.subspan(1, 2), std::span{LENGTHS}.subspan(1, 2), 2);
}

TEST(TouchedBlocks, MixedReadsMatchByteByByteCounting)
{
  // A fixed seed makes a failure reproducible.
  std::seed_seq seed{42, 17, 91};
  std::mt19937 rng(seed);
  std::uniform_int_distribution<int> address(0, 8191);
  std::uniform_int_distribution<int> length(1, 128);
  for (int trial = 0; trial < 100; ++trial)
  {
    std::array<long long, 32> starts{};
    std::array<int, 32> lengths{};
    std::set<long long> expected;
    for (std::size_t i = 0; i < starts.size(); ++i)
    {
      starts[i]  = address(rng);
      lengths[i] = length(rng);
      // Visit every byte so the reference works independently of the endpoint shortcut.
      for (int byte = 0; byte < lengths[i]; ++byte)
      {
        expected.insert((starts[i] + byte) / 128);
      }
    }
    SCOPED_TRACE(trial);
    check_blocks(starts, lengths, static_cast<long long>(expected.size()));
  }
}

TEST(TouchedBlocks, MaximumReadCountWithRepeatedCrossings)
{
  std::vector<long long> starts(200'000, 127);
  std::vector<int> lengths(200'000, 2);
  check_blocks(starts, lengths, 2);
}

TEST(TouchedBlocks, MaximumNumberOfDistinctBlocks)
{
  std::vector<long long> starts(200'000);
  std::vector<int> lengths(starts.size(), 2);
  for (std::size_t i = 0; i < starts.size(); ++i)
  {
    // Read the boundary between blocks 2*i and 2*i+1.
    starts[i] = (256LL * static_cast<long long>(i)) + 127;
  }
  check_blocks(starts, lengths, 400'000);
}
} // namespace
