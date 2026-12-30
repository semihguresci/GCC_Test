#ifndef POWER_HPP
#define POWER_HPP

inline int power_iterative(int base, const int exponent)
{
  if (exponent <= 0)
  {
    return 1;
  }
  unsigned remaining = static_cast<unsigned>(exponent);
  int result         = 1;
  while (remaining > 0)
  {
    if (remaining % 2 == 1)
    {
      result *= base;
    }
    remaining /= 2;
    if (remaining > 0)
    {
      base *= base;
    }
  }
  return result;
}

inline int power_recursive(int base, int exponent)
{
  if (exponent == 0)
  {
    return 1;
  }
  if (exponent == 1)
  {
    return base;
  }
  if (exponent % 2 == 0)
  {
    return power_recursive(base * base, exponent / 2);
  }
  return base * power_recursive(base * base, exponent / 2);
}

inline int power_bitwise(int base, const int exponent)
{
  if (exponent <= 0)
  {
    return 1;
  }
  unsigned remaining = static_cast<unsigned>(exponent);
  int result         = 1;
  while (remaining > 0)
  {
    if (remaining & 1U)
    {
      result *= base;
    }
    remaining >>= 1U;
    if (remaining > 0)
    {
      base *= base;
    }
  }
  return result;
}

#endif // ! POWER_HPP
