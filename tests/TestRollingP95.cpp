#include "RollingP95.hpp"
#include "GTestCommon.hpp"

#include <array>
#include <cstddef>
#include <limits>
#include <numeric>
#include <random>
#include <vector>

namespace {
void CheckP95(const std::vector<int>& frames, int width,
              const std::vector<int>& expected) {
  SCOPED_TRACE(width);
  EXPECT_EQ(RollingP95::rolling_p95_brute_force(frames, width), expected);
  EXPECT_EQ(RollingP95::rolling_p95_nth_element(frames, width), expected);
  EXPECT_EQ(RollingP95::rolling_p95_multiset(frames, width), expected);
}

TEST(RollingP95, NoCompleteWindow) {
  CheckP95({}, 1, {});
  CheckP95({1, 2}, 4, {});
  CheckP95({1, 2}, std::numeric_limits<int>::max(), {});
}

TEST(RollingP95, NonpositiveWidths) {
  CheckP95({1, 2}, 0, {});
  CheckP95({1, 2}, -1, {});
}

TEST(RollingP95, WidthOneReturnsEveryFrame) {
  CheckP95({7, 0, 3, 3}, 1, {7, 0, 3, 3});
}

TEST(RollingP95, WidthTwoReturnsRollingMaximum) {
  CheckP95({9, 1, 4, 2, 8}, 2, {9, 4, 4, 8});
}

TEST(RollingP95, NearestRankBoundaries) {
  // For ordered inputs 1..w, the returned value equals the one-based rank.
  const auto check = [](int width, int rank) {
    std::vector<int> frames(static_cast<std::size_t>(width));
    std::iota(frames.begin(), frames.end(), 1);
    CheckP95(frames, width, {rank});
  };
  check(19, 19);
  check(20, 19);
  check(21, 20);
  check(39, 38);
  check(40, 38);
}

TEST(RollingP95, OutgoingMaximumThenMinimum) {
  CheckP95({100, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
            12, 13, 14, 15, 16, 17, 18, 19, 1, 20},
           20, {19, 18, 19});
}

TEST(RollingP95, EqualValuesStraddlePartition) {
  // At width 20 the second largest is returned. Evict one 7 at a time.
  std::vector<int> frames(20, 3);
  frames[0] = frames[1] = 7;
  frames.insert(frames.end(), {1, 1});
  CheckP95(frames, 20, {7, 3, 3});
}

TEST(RollingP95, AllEqualAcrossManyWindows) {
  CheckP95(std::vector<int>(100, 42), 40, std::vector<int>(61, 42));
}

TEST(RollingP95, MatchesIndependentSelectionAtEveryWidth) {
  constexpr std::size_t kValueCount = 23;
  std::mt19937 rng(42);
  std::vector<int> frames(80);
  for (auto& frame : frames) frame = static_cast<int>(rng() % kValueCount);

  for (int w = 1; w <= static_cast<int>(frames.size()); ++w) {
    const int rank = (95 * w + 99) / 100;
    std::vector<int> expected;
    for (auto first = frames.begin(); first <= frames.end() - w; ++first) {
      // Count small frame values directly, independently of all three algorithms.
      std::array<int, kValueCount> counts{};
      for (auto it = first; it != first + w; ++it) {
        ++counts[static_cast<std::size_t>(*it)];
      }
      int cumulative = 0;
      for (std::size_t value = 0; value < counts.size(); ++value) {
        cumulative += counts[value];
        if (cumulative >= rank) {
          expected.push_back(static_cast<int>(value));
          break;
        }
      }
    }
    CheckP95(frames, w, expected);
  }
}
}  // namespace
