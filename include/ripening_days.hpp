/*
Multi-source BFS, queue, matrix traversal, parallel propagation

You are given a rectangular grid representing an orchard.

Each cell contains one of the following values.
Character	Meaning	Visualization
R	Ripe fruit	🟥
.	Unripe fruit	🟩
#	Empty plot / obstacle	⬛
Every day, each ripe fruit causes its adjacent unripe neighbors to become ripe.

There are four possible directions.
- Up
- Down
- Left
- Right
Diagonal propagation is prohibited.

All ripe fruits propagate simultaneously. Newly ripened fruits can start spreading ripeness on the following day.

Your task is to return the minimum number of days required for all fruits to become ripe.
- Return 0 if all fruits are already ripe.
- Return -1 if some fruits can never become ripe.

Constraints
- 1 <= rows, columns
- rows * columns <= 1,000,000
- All rows have equal length.
*/
#ifndef RIPENING_DAYS_HPP
#define RIPENING_DAYS_HPP

#include <algorithm>
#include <cstddef>
#include <queue>
#include <string>
#include <utility>
#include <vector>

namespace ripening_days
{
[[nodiscard]] inline int ripening_days(const std::vector<std::string>& grid)
{
  // With no unripe fruit, even an empty grid needs no queue or working storage.
  if (std::ranges::none_of(grid, [](const std::string& row) {
        return row.contains('.');
      }))
  {
    return 0;
  }

  const int rows = static_cast<int>(grid.size());
  const int cols = static_cast<int>(grid.front().size());

  std::queue<std::pair<int, int>> frontier;
  int unripe = 0;

  for (int r = 0; r < rows; ++r)
  {
    for (int c = 0; c < cols; ++c)
    {
      const char cell = grid[r][c];
      if (cell == 'R')
      {
        frontier.emplace(r, c);
      }
      else if (cell == '.')
      {
        ++unripe;
      }
    }
  }

  if (frontier.empty())
  {
    return -1;
  }

  // Only allocate the working copy when propagation is possible. A single
  // row-major buffer avoids a separate string object for each row.
  std::string state;
  state.reserve(grid.size() * grid.front().size());
  for (const auto& row : grid)
  {
    state += row;
  }

  int days                       = 0;
  constexpr int DIRECTIONS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

  while (!frontier.empty() && unripe > 0)
  {
    // Newly ripened fruit must wait until the next day to spread.
    const auto today = frontier.size();
    for (std::size_t i = 0; i < today; ++i)
    {
      const auto [r, c] = frontier.front();
      frontier.pop();

      for (const auto& [dr, dc] : DIRECTIONS)
      {
        const int nr = r + dr;
        const int nc = c + dc;

        // Check both coordinates before indexing so a horizontal step cannot wrap into another row.
        const int index = (nr * cols) + nc;
        if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || state[index] != '.')
        {
          continue;
        }

        // Mark on enqueue so two neighbors cannot count the same fruit twice.
        state[index] = 'R';
        --unripe;
        frontier.emplace(nr, nc);
      }
    }
    ++days;
  }
  return unripe == 0 ? days : -1;
}

// Alternative BFS with a contiguous FIFO of row-major cell indices.
// A moving head avoids erasing from the front. Processed indices stay in the
// vector, so a narrow frontier can use more memory than the queue version.
[[nodiscard]] inline int ripening_days_vector(const std::vector<std::string>& grid)
{
  const auto contains = [&grid](char cell) {
    return std::ranges::any_of(grid, [cell](const std::string& row) {
      return row.contains(cell);
    });
  };
  if (!contains('.'))
  {
    return 0;
  }
  if (!contains('R'))
  {
    return -1;
  }

  const int cols       = static_cast<int>(grid.front().size());
  const int cell_count = static_cast<int>(grid.size()) * cols;

  // Each cell can be queued at most once. The limit of 1,000,000 cells
  // keeps linear indices in range for int and bounds both allocations.
  std::vector<char> state;
  std::vector<int> frontier;
  state.reserve(cell_count);
  frontier.reserve(cell_count);
  int unripe = 0;
  for (const auto& row : grid)
  {
    for (const char cell : row)
    {
      if (cell == 'R')
      {
        frontier.push_back(static_cast<int>(state.size()));
      }
      else if (cell == '.')
      {
        ++unripe;
      }
      state.push_back(cell);
    }
  }

  const auto ripen = [&](int index) {
    if (index >= 0 && index < cell_count && state[index] == '.')
    {
      state[index] = 'R';
      --unripe;
      frontier.push_back(index);
    }
  };

  int days         = 0;
  std::size_t head = 0;
  while (head < frontier.size() && unripe > 0)
  {
    // Appended indices belong to tomorrow, even as the vector grows.
    const auto day_end = frontier.size();
    while (head < day_end)
    {
      const int index = frontier[head++];
      ripen(index - cols);
      ripen(index + cols);

      // Linear neighbors at a row boundary are not horizontal neighbors.
      const int col = index % cols;
      if (col > 0)
      {
        ripen(index - 1);
      }
      if (col + 1 < cols)
      {
        ripen(index + 1);
      }
    }
    ++days;
  }
  return unripe == 0 ? days : -1;
}
} // namespace ripening_days
#endif // RIPENING_DAYS_HPP
