#include <array>
#include <cstddef>
#include <string>
#include <vector>

#include "gtest_common.hpp"
#include "ripening_days.hpp"

namespace
{
using Grid = std::vector<std::string>;

void check_days(const Grid& grid, int expected)
{
  EXPECT_EQ(ripening_days::ripening_days(grid), expected) << ::testing::PrintToString(grid);
  EXPECT_EQ(ripening_days::ripening_days_vector(grid), expected) << ::testing::PrintToString(grid);
}

TEST(RipeningDays, SingleCell)
{
  check_days({"R"}, 0);
  check_days({"."}, -1);
  check_days({"#"}, 0);
}

TEST(RipeningDays, NoUnripeFruit)
{
  check_days({"###", "###"}, 0);
  check_days({"R##", "#RR"}, 0);
}

TEST(RipeningDays, NoRipeSource)
{
  check_days({"..#", "..."}, -1);
}

TEST(RipeningDays, NewlyRipenedFruitMustWaitUntilTomorrow)
{
  check_days({"R...."}, 4);
}

TEST(RipeningDays, SpreadsBothWaysInOneColumn)
{
  check_days({".", ".", "R", ".", "."}, 2);
}

TEST(RipeningDays, SpreadsUpAndLeftInRectangularGrid)
{
  check_days({"...", "..R"}, 3);
}

TEST(RipeningDays, DiagonalContactCannotCrossObstacles)
{
  check_days({"R#", "#."}, -1);
}

TEST(RipeningDays, AdjacentIndicesCannotWrapAcrossRows)
{
  check_days({"##R", ".##"}, -1);
  check_days({"##.", "R##"}, -1);
}

TEST(RipeningDays, TakesDetourAroundWall)
{
  check_days({"R#.", ".#.", "..."}, 6);
}

TEST(RipeningDays, MultipleSourcesSpreadSimultaneously)
{
  check_days({"R.....R"}, 3);
}

TEST(RipeningDays, TwoSourcesReachingSameFruitCountItOnce)
{
  // Both sources reach the top middle cell on day one. Two more days are needed below it.
  check_days({"R.R", "#.#", "#.#"}, 3);
}

TEST(RipeningDays, OneUnreachableRegionPreventsCompletion)
{
  check_days({"R.#.", "..#."}, -1);
}

TEST(RipeningDays, DisconnectedRegionsFinishOnSlowestDay)
{
  check_days({"R.#...R"}, 3);
}

TEST(RipeningDays, PreservesCallerGrid)
{
  Grid grid{"R..", ".#."};
  check_days(grid, 3);
  EXPECT_EQ(grid, (Grid{"R..", ".#."}));
}

TEST(RipeningDays, MillionCellRowNeedsOneDayPerStep)
{
  Grid grid{std::string(1'000'000, '.')};
  grid.front().front() = 'R';
  check_days(grid, 999'999);
}

TEST(RipeningDays, MillionCellSquareWithOppositeSources)
{
  Grid grid(1'000, std::string(1'000, '.'));
  grid.front().front() = 'R';
  grid.back().back()   = 'R';
  check_days(grid, 999);
}

TEST(RipeningDays, MillionCellsWithOneUnripeFruit)
{
  Grid grid(1'000, std::string(1'000, 'R'));
  grid.back().back() = '.';
  check_days(grid, 1);
}

bool has_ripe_neighbor(const Grid& grid, std::size_t row, std::size_t col)
{
  return (row > 0 && grid[row - 1][col] == 'R') || (row + 1 < grid.size() && grid[row + 1][col] == 'R')
      || (col > 0 && grid[row][col - 1] == 'R') || (col + 1 < grid[row].size() && grid[row][col + 1] == 'R');
}

// Simulate the rules directly. Every cell reads yesterday's grid, so traversal order cannot
// cause a chain reaction within a day. This provides an independent check of the queue logic.
int simulate_days(Grid grid)
{
  int days = 0;
  while (true)
  {
    auto next   = grid;
    bool unripe = false;
    for (std::size_t row = 0; row < grid.size(); ++row)
    {
      for (std::size_t col = 0; col < grid[row].size(); ++col)
      {
        if (grid[row][col] != '.')
        {
          continue;
        }
        unripe = true;
        if (has_ripe_neighbor(grid, row, col))
        {
          next[row][col] = 'R';
        }
      }
    }
    if (next == grid)
    {
      return unripe ? -1 : days;
    }
    grid.swap(next);
    ++days;
  }
}

TEST(RipeningDays, MatchesDailySimulationForEveryGridUpToThreeByThree)
{
  constexpr std::array CELLS{'R', '.', '#'};
  for (std::size_t rows = 1; rows <= 3; ++rows)
  {
    for (std::size_t cols = 1; cols <= 3; ++cols)
    {
      Grid grid(rows, std::string(cols, '.'));
      std::size_t patterns = 1;
      for (std::size_t i = 0; i < rows * cols; ++i)
      {
        patterns *= CELLS.size();
      }
      // Each base-three digit selects one cell, covering 21,297 grids across all shapes.
      for (std::size_t pattern = 0; pattern < patterns; ++pattern)
      {
        auto digits = pattern;
        for (auto& row : grid)
        {
          for (char& cell : row)
          {
            cell = CELLS[digits % CELLS.size()];
            digits /= CELLS.size();
          }
        }
        const auto expected = simulate_days(grid);
        ASSERT_EQ(ripening_days::ripening_days(grid), expected) << ::testing::PrintToString(grid);
        ASSERT_EQ(ripening_days::ripening_days_vector(grid), expected) << ::testing::PrintToString(grid);
      }
    }
  }
}
} // namespace
