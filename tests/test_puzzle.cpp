#include <iterator>
#include <limits>

#include "gtest_common.hpp"
#include "puzzle.hpp"

TEST(Puzzle, FactorialTest)
{
  EXPECT_EQ(puzzle::factorial(0), 1);
  EXPECT_EQ(puzzle::factorial(1), 1);
  EXPECT_EQ(puzzle::factorial(2), 2);
  EXPECT_EQ(puzzle::factorial(3), 6);
  EXPECT_EQ(puzzle::factorial(5), 120);
  EXPECT_EQ(puzzle::factorial(6), 720);
  EXPECT_EQ(puzzle::factorial(7), 5040);
  EXPECT_EQ(puzzle::factorial(10), 3628800);
  EXPECT_THROW(puzzle::factorial(-1), std::invalid_argument);
  EXPECT_THROW(puzzle::factorial(-5), std::invalid_argument);
}

TEST(Puzzle, CombinationsTest)
{
  EXPECT_THROW(puzzle::combinations(-1, 2), std::invalid_argument);
  EXPECT_THROW(puzzle::combinations(5, -1), std::invalid_argument);
  EXPECT_THROW(puzzle::combinations(3, 5), std::invalid_argument);

  {
    std::vector<std::vector<int>> result   = puzzle::combinations(5, 0);
    std::vector<std::vector<int>> expected = {{}};
    EXPECT_EQ(result, expected);
  }
  {
    std::vector<std::vector<int>> result   = puzzle::combinations(0, 0);
    std::vector<std::vector<int>> expected = {{}};
    EXPECT_EQ(result, expected);
  }
  {
    std::vector<std::vector<int>> result   = puzzle::combinations(3, 1);
    std::vector<std::vector<int>> expected = {{1}, {2}, {3}};
    EXPECT_EQ(result, expected);
  }
  {
    std::vector<std::vector<int>> result   = puzzle::combinations(3, 3);
    std::vector<std::vector<int>> expected = {{1, 2, 3}};
    EXPECT_EQ(result, expected);
  }
  {
    std::vector<std::vector<int>> result   = puzzle::combinations(4, 2);
    std::vector<std::vector<int>> expected = {{1, 2}, {1, 3}, {1, 4}, {2, 3}, {2, 4}, {3, 4}};
    EXPECT_EQ(result, expected);
  }
  {
    std::vector<std::vector<int>> result   = puzzle::combinations(5, 3);
    std::vector<std::vector<int>> expected = {
      {1, 2, 3},
      {1, 2, 4},
      {1, 2, 5},
      {1, 3, 4},
      {1, 3, 5},
      {1, 4, 5},
      {2, 3, 4},
      {2, 3, 5},
      {2, 4, 5},
      {3, 4, 5},
    };
    EXPECT_EQ(result, expected);
  }
}

TEST(Puzzle, PermutationsTest)
{
  {
    std::string key;
    std::vector<std::string> result   = puzzle::permutations_recursive(key, 0, std::ssize(key) - 1);
    std::vector<std::string> expected = {};
    EXPECT_EQ(result, expected);
  }
  {
    std::string key;
    std::vector<std::string> result   = puzzle::permutations_iterative(key, 0, std::ssize(key) - 1);
    std::vector<std::string> expected = {};
    EXPECT_EQ(result, expected);
  }

  {
    std::string key                   = "a";
    std::vector<std::string> result   = puzzle::permutations_recursive(key, 0, std::ssize(key) - 1);
    std::vector<std::string> expected = {"a"};
    EXPECT_EQ(result, expected);
  }

  {
    std::string key                   = "a";
    std::vector<std::string> result   = puzzle::permutations_iterative(key, 0, std::ssize(key) - 1);
    std::vector<std::string> expected = {"a"};
    EXPECT_EQ(result, expected);
  }

  {
    std::string key                   = "ab";
    std::vector<std::string> result   = puzzle::permutations_recursive(key, 0, std::ssize(key) - 1);
    std::vector<std::string> expected = {"ab", "ba"};
    EXPECT_EQ(result, expected);
  }
  {
    std::string key                   = "ab";
    std::vector<std::string> result   = puzzle::permutations_iterative(key, 0, std::ssize(key) - 1);
    std::vector<std::string> expected = {"ab", "ba"};
    EXPECT_EQ(result, expected);
  }
  {
    std::string key                   = "abc";
    std::vector<std::string> result   = puzzle::permutations_recursive(key, 0, std::ssize(key) - 1);
    std::vector<std::string> expected = {"abc", "acb", "bac", "bca", "cba", "cab"};
    EXPECT_EQ(result, expected);
  }
  {
    std::string key                   = "abc";
    std::vector<std::string> result   = puzzle::permutations_iterative(key, 0, std::ssize(key) - 1);
    std::vector<std::string> expected = {"abc", "bac", "cab", "acb", "bca", "cba"};
    EXPECT_EQ(result, expected);
  }
  {
    std::string key                   = "abcd";
    std::vector<std::string> result   = puzzle::permutations_recursive(key, 1, 2);
    std::vector<std::string> expected = {"abcd", "acbd"};
    EXPECT_EQ(result, expected);
  }
  {
    std::string key                   = "abcd";
    std::vector<std::string> result   = puzzle::permutations_iterative(key, 1, 2);
    std::vector<std::string> expected = {"abcd", "acbd"};
    EXPECT_EQ(result, expected);
  }
}

TEST(Puzzle, PowerModuloTest)
{
  EXPECT_EQ(puzzle::power_modulo(2, 10, 100), 24);
  EXPECT_EQ(puzzle::power_modulo(3, 5, 11), 1);
  EXPECT_EQ(puzzle::power_modulo(5, 0, 10), 1);
  EXPECT_EQ(puzzle::power_modulo(0, 5, 10), 0);
  EXPECT_EQ(puzzle::power_modulo(123, 456, 1), 0);
  EXPECT_THROW(puzzle::power_modulo(2, 10, 0), std::invalid_argument);
}

TEST(Puzzle, IntegerSqrtTest)
{
  EXPECT_EQ(puzzle::integer_sqrt(0), 0);
  EXPECT_EQ(puzzle::integer_sqrt(1), 1);
  EXPECT_EQ(puzzle::integer_sqrt(4), 2);
  EXPECT_EQ(puzzle::integer_sqrt(16), 4);
  EXPECT_EQ(puzzle::integer_sqrt(100), 10);
  EXPECT_EQ(puzzle::integer_sqrt(4294967296LL), 65536);
  EXPECT_EQ(puzzle::integer_sqrt(std::numeric_limits<long long>::max()), 3037000499LL);
  EXPECT_THROW(puzzle::integer_sqrt(-1), std::invalid_argument);
}

TEST(Puzzle, IsPrimeTest)
{
  EXPECT_EQ(puzzle::is_prime(0), false);
  EXPECT_EQ(puzzle::is_prime(1), false);
  EXPECT_EQ(puzzle::is_prime(4), false);
  EXPECT_EQ(puzzle::is_prime(16), false);
  EXPECT_EQ(puzzle::is_prime(100), false);
  EXPECT_EQ(puzzle::is_prime(-1), false);
  EXPECT_EQ(puzzle::is_prime(2), true);
  EXPECT_EQ(puzzle::is_prime(3), true);
  EXPECT_EQ(puzzle::is_prime(5), true);
  EXPECT_EQ(puzzle::is_prime(29), true);
  EXPECT_EQ(puzzle::is_prime(21179), true);
}

TEST(Puzzle, PascalTriangleRowTest)
{
  {
    std::vector<int> result = {1};
    EXPECT_EQ(puzzle::pascal_triangle_row(0), result);
  }
  {
    std::vector<int> result = {1, 1};
    EXPECT_EQ(puzzle::pascal_triangle_row(1), result);
  }
  {
    std::vector<int> result = {1, 4, 6, 4, 1};
    EXPECT_EQ(puzzle::pascal_triangle_row(4), result);
  }
  EXPECT_THROW(puzzle::pascal_triangle_row(-1), std::invalid_argument);
}

int main(int argc, char** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
