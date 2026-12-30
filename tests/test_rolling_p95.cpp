#include <array>
#include <cstddef>
#include <iterator>
#include <limits>
#include <numeric>
#include <random>
#include <vector>

#include "gtest_common.hpp"
#include "rolling_p95.hpp"

namespace
{
void check_p95(const std::vector<int>& frames, int width, const std::vector<int>& expected)
{
  SCOPED_TRACE(width);
  EXPECT_EQ(rolling_p95::rolling_p95_brute_force(frames, width), expected);
  EXPECT_EQ(rolling_p95::rolling_p95_nth_element(frames, width), expected);
  EXPECT_EQ(rolling_p95::rolling_p95_multiset(frames, width), expected);
}

TEST(RollingP95, NoCompleteWindow)
{
  check_p95({}, 1, {});
  check_p95({1, 2}, 4, {});
  check_p95({1, 2}, std::numeric_limits<int>::max(), {});
}

TEST(RollingP95, NonpositiveWidths)
{
  check_p95({1, 2}, 0, {});
  check_p95({1, 2}, -1, {});
}

TEST(RollingP95, WidthOneReturnsEveryFrame)
{
  check_p95({7, 0, 3, 3}, 1, {7, 0, 3, 3});
}

TEST(RollingP95, WidthTwoReturnsRollingMaximum)
{
  check_p95({9, 1, 4, 2, 8}, 2, {9, 4, 4, 8});
}

TEST(RollingP95, NearestRankBoundaries)
{
  // For ordered inputs 1..w, the returned value equals the one-based rank.
  const auto check = [](int width, int rank) {
    std::vector<int> frames(static_cast<std::size_t>(width));
    std::iota(frames.begin(), frames.end(), 1);
    check_p95(frames, width, {rank});
  };
  check(19, 19);
  check(20, 19);
  check(21, 20);
  check(39, 38);
  check(40, 38);
}

TEST(RollingP95, OutgoingMaximumThenMinimum)
{
  check_p95({100, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 1, 20}, 20, {19, 18, 19});
}

TEST(RollingP95, EqualValuesStraddlePartition)
{
  // At width 20 the second largest is returned. Evict one 7 at a time.
  std::vector<int> frames(20, 3);
  frames[0] = frames[1] = 7;
  frames.insert(frames.end(), {1, 1});
  check_p95(frames, 20, {7, 3, 3});
}

TEST(RollingP95, AllEqualAcrossManyWindows)
{
  check_p95(std::vector<int>(100, 42), 40, std::vector<int>(61, 42));
}

TEST(RollingP95, MatchesIndependentSelectionAtEveryWidth)
{
  constexpr std::size_t VALUE_COUNT = 23;
  // Keep failures reproducible across runs.
  std::seed_seq seed{42, 17, 91};
  std::mt19937 rng(seed);
  std::vector<int> frames(80);
  for (auto& frame : frames)
  {
    frame = static_cast<int>(rng() % VALUE_COUNT);
  }

  for (int w = 1; w <= std::ssize(frames); ++w)
  {
    const int rank = ((95 * w) + 99) / 100;
    std::vector<int> expected;
    for (auto first = frames.begin(); first <= frames.end() - w; ++first)
    {
      // Count small frame values directly, independently of all three algorithms.
      std::array<int, VALUE_COUNT> counts{};
      for (auto it = first; it != first + w; ++it)
      {
        ++counts[static_cast<std::size_t>(*it)];
      }
      int cumulative = 0;
      for (std::size_t value = 0; value < counts.size(); ++value)
      {
        cumulative += counts[value];
        if (cumulative >= rank)
        {
          expected.push_back(static_cast<int>(value));
          break;
        }
      }
    }
    check_p95(frames, w, expected);
  }
}
} // namespace
