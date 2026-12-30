#include "gtest_common.hpp"
#include "n_queens_problem.hpp"

TEST(NQueensProblem, Empty)
{
  NQueensSolver solver(0);
  EXPECT_EQ(solver.solve(), 1);
}

TEST(NQueensProblem, One)
{
  NQueensSolver solver(1);
  EXPECT_EQ(solver.solve(), 1);
}

TEST(NQueensProblem, Two)
{
  NQueensSolver solver(1);
  EXPECT_EQ(solver.solve(), 1);
}

TEST(NQueensProblem, Four)
{
  NQueensSolver solver(4);
  EXPECT_EQ(solver.solve(), 2);
}

TEST(NQueensProblem, Eight)
{
  NQueensSolver solver(8);
  EXPECT_EQ(solver.solve(), 92);
}

TEST(NQueensProblem, Ten)
{
  NQueensSolver solver(10);
  EXPECT_EQ(solver.solve(), 724);
}

int main(int argc, char** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
