#include "gtest_common.hpp"
#include "row_col_word_search.hpp"

TEST(RowColWordSearch, ExampleFOAMInFirstColumn)
{
  const std::vector<std::vector<char>> board = {
    {'F', 'A', 'C', 'I'},
    {'O', 'B', 'Q', 'P'},
    {'A', 'N', 'O', 'B'},
    {'M', 'A', 'S', 'S'},
  };

  EXPECT_TRUE(RowColWordSearch::exists(board, "FOAM"));
}

TEST(RowColWordSearch, ExampleMASSInLastRow)
{
  const std::vector<std::vector<char>> board = {
    {'F', 'A', 'C', 'I'},
    {'O', 'B', 'Q', 'P'},
    {'A', 'N', 'O', 'B'},
    {'M', 'A', 'S', 'S'},
  };

  EXPECT_TRUE(RowColWordSearch::exists(board, "MASS"));
}

TEST(RowColWordSearch, FindsRowSubstringNotStartingAtZero)
{
  const std::vector<std::vector<char>> board = {
    {'F', 'A', 'C', 'I'},
    {'O', 'B', 'Q', 'P'},
    {'A', 'N', 'O', 'B'},
    {'M', 'A', 'S', 'S'},
  };

  EXPECT_TRUE(RowColWordSearch::exists(board, "ACI"));
}

TEST(RowColWordSearch, FindsColumnSubstringNotStartingAtZero)
{
  const std::vector<std::vector<char>> board = {
    {'F', 'A', 'C', 'I'},
    {'O', 'B', 'Q', 'P'},
    {'A', 'N', 'O', 'B'},
    {'M', 'A', 'S', 'S'},
  };

  EXPECT_TRUE(RowColWordSearch::exists(board, "BN"));
}

TEST(RowColWordSearch, RejectsDiagonal)
{
  const std::vector<std::vector<char>> board = {
    {'F', 'A', 'C', 'I'},
    {'O', 'B', 'Q', 'P'},
    {'A', 'N', 'O', 'B'},
    {'M', 'A', 'S', 'S'},
  };

  EXPECT_FALSE(RowColWordSearch::exists(board, "FBO"));
}

TEST(RowColWordSearch, RejectsTurningPath)
{
  const std::vector<std::vector<char>> board = {
    {'F', 'A', 'C', 'I'},
    {'O', 'B', 'Q', 'P'},
    {'A', 'N', 'O', 'B'},
    {'M', 'A', 'S', 'S'},
  };

  EXPECT_FALSE(RowColWordSearch::exists(board, "FOB"));
}

TEST(RowColWordSearch, RejectsReverseDirection)
{
  const std::vector<std::vector<char>> board = {
    {'F', 'A', 'C', 'I'},
    {'O', 'B', 'Q', 'P'},
    {'A', 'N', 'O', 'B'},
    {'M', 'A', 'S', 'S'},
  };

  EXPECT_FALSE(RowColWordSearch::exists(board, "SSAM"));

  EXPECT_FALSE(RowColWordSearch::exists(board, "MAOF"));
}

TEST(RowColWordSearch, RejectsNotPresent)
{
  const std::vector<std::vector<char>> board = {
    {'F', 'A', 'C', 'I'},
    {'O', 'B', 'Q', 'P'},
    {'A', 'N', 'O', 'B'},
    {'M', 'A', 'S', 'S'},
  };

  EXPECT_FALSE(RowColWordSearch::exists(board, "FACE"));
  EXPECT_FALSE(RowColWordSearch::exists(board, "NOPE"));
}

TEST(RowColWordSearch, WordLongerThanAnyRowOrCol)
{
  const std::vector<std::vector<char>> board = {
    {'A', 'B'},
    {'C', 'D'},
  };

  EXPECT_FALSE(RowColWordSearch::exists(board, "ABCDE"));
}

TEST(RowColWordSearch, EmptyWordReturnsTrue)
{
  const std::vector<std::vector<char>> board = {
    {'A', 'B'},
    {'C', 'D'},
  };

  EXPECT_TRUE(RowColWordSearch::exists(board, ""));
}

TEST(RowColWordSearch, EmptyBoardReturnsFalseUnlessEmptyWord)
{
  const std::vector<std::vector<char>> empty_board;
  EXPECT_FALSE(RowColWordSearch::exists(empty_board, "A"));
  EXPECT_TRUE(RowColWordSearch::exists(empty_board, ""));
}

TEST(RowColWordSearch, NonRectangularBoardReturnsFalse)
{
  const std::vector<std::vector<char>> jagged = {
    {'A', 'B', 'C'},
    {'D', 'E'},
    {'F', 'G', 'H'},
  };

  EXPECT_FALSE(RowColWordSearch::exists(jagged, "AB"));
}
