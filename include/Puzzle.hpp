#ifndef PUZZLE_HPP
#define PUZZLE_HPP

#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace puzzle
{
inline int factorial(int n)
{
  if (n < 0)
  {
    throw std::invalid_argument("Factorial is not defined for negative numbers.");
  }
  if (n == 0)
  {
    return 1;
  }
  int result = 1;
  for (int i = 2; i <= n; ++i)
  {
    result *= i;
  }
  return result;
}

inline std::vector<std::vector<int>> combinations(int n, int k)
{
  if (n < 0 || k < 0 || k > n)
  {
    throw std::invalid_argument("Invalid arguments.");
  }
  std::vector<std::vector<int>> result;
  std::vector<int> combination;
  const auto visit = [&](const auto& self, int start) -> void {
    if (combination.size() == static_cast<std::size_t>(k))
    {
      result.push_back(combination);
      return;
    }
    for (int i = start; i <= n; ++i)
    {
      combination.push_back(i);
      self(self, i + 1);
      combination.pop_back();
    }
  };
  visit(visit, 1);
  return result;
}

inline std::vector<std::string> permutations_recursive(std::string key, std::ptrdiff_t left, std::ptrdiff_t right)
{
  std::vector<std::string> result;
  if (left == right)
  {
    result.push_back(key);
    return result;
  }

  for (auto i = left; i <= right; ++i)
  {
    std::swap(key[left], key[i]);
    std::vector<std::string> sub_permutations = permutations_recursive(key, left + 1, right);
    result.insert(result.end(), sub_permutations.begin(), sub_permutations.end());
    std::swap(key[left], key[i]);
  }

  return result;
}

inline std::vector<std::string> permutations_iterative(std::string key, std::ptrdiff_t left, std::ptrdiff_t right)
{
  std::vector<std::string> result;
  if (left > right)
  {
    return result;
  }

  if (key.empty())
  {
    result.emplace_back("");
    return result;
  }

  const auto n = right - left + 1;

  std::vector<std::ptrdiff_t> indexes(n, 0);

  result.push_back(key);

  std::ptrdiff_t i = 0;
  while (i < n)
  {
    if (indexes[i] < i)
    {
      if (i % 2 == 0)
      {
        std::swap(key[left], key[left + i]);
      }
      else
      {
        std::swap(key[left + indexes[i]], key[left + i]);
      }

      result.push_back(key);

      indexes[i]++;
      i = 0;
    }
    else
    {
      indexes[i] = 0;
      i++;
    }
  }

  return result;
}

inline auto power_modulo(long long base, const long long exponent, long long m) -> long long
{
  if (m == 0)
  {
    throw std::invalid_argument("Modulus (m) cannot be zero.");
  }
  if (exponent <= 0)
  {
    return 1;
  }
  auto remaining   = static_cast<unsigned long long>(exponent);
  long long result = 1;
  base %= m;
  while (remaining > 0)
  {
    if (remaining % 2 == 1)
    {
      result = (result * base) % m;
    }
    remaining /= 2;
    if (remaining > 0)
    {
      base = (base * base) % m;
    }
  }
  return result;
}

inline auto integer_sqrt(long long n) -> long long
{
  if (n < 0)
  {
    throw std::invalid_argument("Cannot compute square root of negative number.");
  }
  if (n < 2)
  {
    return n;
  }

  long long x = n;

  while (x > n / x)
  {
    x = std::midpoint(n / x, x);
  }
  return x;
}

inline auto is_prime(long long n) -> bool
{
  if (n <= 1)
  {
    return false;
  }
  if (n == 2)
  {
    return true;
  }
  if (n % 2 == 0)
  {
    return false;
  }

  std::vector<bool> prime(n + 1, true);

  for (long long i = 2; i * i <= n; ++i)
  {
    if (prime[i])
    {
      for (long long j = i * i; j <= n; j += i)
      {
        prime[j] = false;
      }
    }
  }
  return prime[n];
}

inline auto pascal_triangle_row(int n) -> std::vector<int>
{
  if (n < 0)
  {
    throw std::invalid_argument("Invalid argument.");
  }
  std::vector<int> result(n + 1, 0);
  result[0] = 1;
  for (int i = 1; i <= n; ++i)
  {
    result[i] = result[i - 1] * (n - i + 1) / i; // Combinatorial Formula nCk
  }
  return result;
}
} // namespace puzzle
#endif // !PUZZLE_HPP
