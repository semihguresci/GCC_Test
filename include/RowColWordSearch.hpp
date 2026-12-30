/*
 Given a 2D matrix of characters and a target word, write a function that
 returns whether the word can be found in the matrix by going left-to-right, or
 up-to-down. For example, given the following matrix: [['F', 'A', 'C', 'I'],
 ['O', 'B', 'Q', 'P'], ['A', 'N', 'O', 'B'], ['M', 'A', 'S', 'S']] and the
 target word 'FOAM', you should return true, since it's the leftmost column.
 Similarly, given the target word 'MASS', you should return true, since it's the
 last row.
*/

#ifndef ROW_COL_WORD_SEARCH_HPP
#define ROW_COL_WORD_SEARCH_HPP
#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>
class RowColWordSearch
{
public:
  static bool exists(const std::vector<std::vector<char>>& grid, const std::string& word)
  {
    if (word.empty())
    {
      return true;
    }
    if (grid.empty() || grid.front().empty())
    {
      return false;
    }
    const auto columns = grid.front().size();
    for (const auto& row : grid)
    {
      if (row.size() != columns)
      {
        return false;
      }
    }

    for (const auto& row : grid)
    {
      if (std::search(row.begin(), row.end(), word.begin(), word.end()) != row.end())
      {
        return true;
      }
    }

    if (word.size() > grid.size())
    {
      return false;
    }
    for (std::size_t col = 0; col < columns; ++col)
    {
      for (std::size_t start = 0; start <= grid.size() - word.size(); ++start)
      {
        std::size_t k = 0;
        while (k < word.size() && grid[start + k][col] == word[k])
        {
          ++k;
        }
        if (k == word.size())
        {
          return true;
        }
      }
    }
    return false;
  }
};

#endif // !ROW_COL_WORD_SEARCH_HPP
