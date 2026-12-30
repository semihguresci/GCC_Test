#ifndef FIBONACCI_HPP
#define FIBONACCI_HPP

#include <stdexcept>
#include <vector>

namespace fibonacci
{
template <typename T>
T fibonacci_iterative(T n)
{
  if (n < 0)
  {
    throw std::invalid_argument("Fibonacci is not defined for negative numbers.");
  }
  if (n == 0)
  {
    return 0;
  }
  if (n == 1)
  {
    return 1;
  }

  T prev = 0;
  T curr = 1;

  for (T i = 2; i <= n; ++i)
  {
    T next = prev + curr;
    prev   = curr;
    curr   = next;
  }
  return curr;
}

template <typename T>
class FibonacciMatrix
{
  struct Matrix2x2
  {
    T data[2][2];
  };

public:
  void multiply(Matrix2x2& matrix, Matrix2x2& factor)
  {
    Matrix2x2 temp{};
    temp.data[0][0] = (matrix.data[0][0] * factor.data[0][0]) + (matrix.data[0][1] * factor.data[1][0]);
    temp.data[0][1] = (matrix.data[0][0] * factor.data[0][1]) + (matrix.data[0][1] * factor.data[1][1]);
    temp.data[1][0] = (matrix.data[1][0] * factor.data[0][0]) + (matrix.data[1][1] * factor.data[1][0]);
    temp.data[1][1] = (matrix.data[1][0] * factor.data[0][1]) + (matrix.data[1][1] * factor.data[1][1]);

    matrix.data[0][0] = temp.data[0][0];
    matrix.data[0][1] = temp.data[0][1];
    matrix.data[1][0] = temp.data[1][0];
    matrix.data[1][1] = temp.data[1][1];
  }

  void power(Matrix2x2& matrix, T n)
  {
    Matrix2x2 factor = {{{1, 1}, {1, 0}}};
    Matrix2x2 result = {{{1, 0}, {0, 1}}};

    while (n > 0)
    {
      if (n % 2 != 0)
      {
        multiply(result, factor);
      }
      multiply(factor, factor);
      n /= 2;
    }
    matrix = result;
  }

  T fibonacci(T n)
  {
    if (n < 0)
    {
      throw std::invalid_argument("Fibonacci is not defined for negative numbers.");
    }
    if (n == 0)
    {
      return 0;
    }
    if (n == 1)
    {
      return 1;
    }

    Matrix2x2 matrix = {{{1, 1}, {1, 0}}};
    power(matrix, n - 1);

    return matrix.data[0][0];
  }
};

template <typename T>
T fibonacci_dp(T n)
{
  if (n < 0)
  {
    throw std::invalid_argument("Fibonacci is not defined for negative numbers.");
  }
  if (n == 0)
  {
    return 0;
  }
  if (n == 1)
  {
    return 1;
  }

  std::vector<T> dp(n + 1);
  dp[0] = 0;
  dp[1] = 1;
  for (T i = 2; i <= n; ++i)
  {
    dp[i] = dp[i - 1] + dp[i - 2];
  }
  return dp[n];
}

template <typename T>
T fibonacci_dp_space_optimized(T n)
{
  if (n < 0)
  {
    throw std::invalid_argument("Fibonacci is not defined for negative numbers.");
  }
  if (n == 0)
  {
    return 0;
  }
  if (n == 1)
  {
    return 1;
  }

  T prev2 = 0;
  T prev1 = 1;
  T curr  = 0;
  for (T i = 2; i <= n; ++i)
  {
    curr  = prev1 + prev2;
    prev2 = prev1;
    prev1 = curr;
  }
  return curr;
}

inline int climb_stairs(int n)
{
  if (n <= 2)
  {
    return n;
  }
  int a = 1;
  int b = 2;
  int c = 0;
  for (int i = 3; i <= n; ++i)
  {
    c = a + b;
    a = b;
    b = c;
  }
  return b;
}
} // namespace fibonacci

#endif // FIBONACCI_HPP
