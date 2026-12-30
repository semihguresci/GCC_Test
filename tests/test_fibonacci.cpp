#include "fibonacci.hpp"
#include "gtest_common.hpp"

using namespace fibonacci;

TEST(Fibonacci, FibonacciTests)
{
  std::uint64_t base1    = 0;
  std::uint64_t result1  = 0;
  std::uint64_t base2    = 1;
  std::uint64_t result2  = 1;
  std::uint64_t base3    = 2;
  std::uint64_t result3  = 1;
  std::uint64_t base4    = 3;
  std::uint64_t result4  = 2;
  std::uint64_t base5    = 4;
  std::uint64_t result5  = 3;
  std::uint64_t base6    = 5;
  std::uint64_t result6  = 5;
  std::uint64_t base7    = 10;
  std::uint64_t result7  = 55;
  std::uint64_t base8    = 20;
  std::uint64_t result8  = 6765;
  std::uint64_t base9    = 30;
  std::uint64_t result9  = 832040;
  std::uint64_t base10   = 50;
  std::uint64_t result10 = 12586269025;

  EXPECT_EQ(fibonacci_iterative(base1), result1);
  EXPECT_EQ(fibonacci_iterative(base2), result2);
  EXPECT_EQ(fibonacci_iterative(base3), result3);
  EXPECT_EQ(fibonacci_iterative(base4), result4);
  EXPECT_EQ(fibonacci_iterative(base5), result5);
  EXPECT_EQ(fibonacci_iterative(base6), result6);
  EXPECT_EQ(fibonacci_iterative(base7), result7);
  EXPECT_EQ(fibonacci_iterative(base8), result8);
  EXPECT_EQ(fibonacci_iterative(base9), result9);
  EXPECT_EQ(fibonacci_iterative(base10), result10);

  EXPECT_EQ(fibonacci_dp<std::uint64_t>(base1), result1);
  EXPECT_EQ(fibonacci_dp<std::uint64_t>(base2), result2);
  EXPECT_EQ(fibonacci_dp<std::uint64_t>(base3), result3);
  EXPECT_EQ(fibonacci_dp<std::uint64_t>(base4), result4);
  EXPECT_EQ(fibonacci_dp<std::uint64_t>(base5), result5);
  EXPECT_EQ(fibonacci_dp<std::uint64_t>(base6), result6);
  EXPECT_EQ(fibonacci_dp<std::uint64_t>(base7), result7);
  EXPECT_EQ(fibonacci_dp<std::uint64_t>(base8), result8);
  EXPECT_EQ(fibonacci_dp<std::uint64_t>(base9), result9);
  EXPECT_EQ(fibonacci_dp<std::uint64_t>(base10), result10);

  EXPECT_EQ(fibonacci_dp_space_optimized<std::uint64_t>(base1), result1);
  EXPECT_EQ(fibonacci_dp_space_optimized<std::uint64_t>(base2), result2);
  EXPECT_EQ(fibonacci_dp_space_optimized<std::uint64_t>(base3), result3);
  EXPECT_EQ(fibonacci_dp_space_optimized<std::uint64_t>(base4), result4);
  EXPECT_EQ(fibonacci_dp_space_optimized<std::uint64_t>(base5), result5);
  EXPECT_EQ(fibonacci_dp_space_optimized<std::uint64_t>(base6), result6);
  EXPECT_EQ(fibonacci_dp_space_optimized<std::uint64_t>(base7), result7);
  EXPECT_EQ(fibonacci_dp_space_optimized<std::uint64_t>(base8), result8);
  EXPECT_EQ(fibonacci_dp_space_optimized<std::uint64_t>(base9), result9);
  EXPECT_EQ(fibonacci_dp_space_optimized<std::uint64_t>(base10), result10);

  EXPECT_EQ(FibonacciMatrix<std::uint64_t>().fibonacci(base1), result1);
  EXPECT_EQ(FibonacciMatrix<std::uint64_t>().fibonacci(base2), result2);
  EXPECT_EQ(FibonacciMatrix<std::uint64_t>().fibonacci(base3), result3);
  EXPECT_EQ(FibonacciMatrix<std::uint64_t>().fibonacci(base4), result4);
  EXPECT_EQ(FibonacciMatrix<std::uint64_t>().fibonacci(base5), result5);
  EXPECT_EQ(FibonacciMatrix<std::uint64_t>().fibonacci(base6), result6);
  EXPECT_EQ(FibonacciMatrix<std::uint64_t>().fibonacci(base7), result7);
  EXPECT_EQ(FibonacciMatrix<std::uint64_t>().fibonacci(base8), result8);
  EXPECT_EQ(FibonacciMatrix<std::uint64_t>().fibonacci(base9), result9);
  EXPECT_EQ(FibonacciMatrix<std::uint64_t>().fibonacci(base10), result10);
}

TEST(Fibonacci, ClimbStairsTest)
{
  EXPECT_EQ(climb_stairs(0), 0);
  EXPECT_EQ(climb_stairs(1), 1);
  EXPECT_EQ(climb_stairs(2), 2);

  EXPECT_EQ(climb_stairs(3), 3);
  EXPECT_EQ(climb_stairs(4), 5);
  EXPECT_EQ(climb_stairs(5), 8);

  EXPECT_EQ(climb_stairs(10), 89);
  EXPECT_EQ(climb_stairs(20), 10946);

  EXPECT_EQ(climb_stairs(45), 1836311903);
}

int main(int argc, char** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
