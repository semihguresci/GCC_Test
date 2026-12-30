#ifndef REVERSE_3_TRICK_HPP
#define REVERSE_3_TRICK_HPP

/*
Given an array and a number k that's smaller than the length of the array,
rotate the array to the right k elements in-place.
*/

#include <algorithm>
#include <utility>
#include <vector>

namespace reverse3_trick
{
inline void rotate_right(std::vector<int>& a, int k)
{
  if (k <= 0 || std::cmp_greater(k, a.size()))
  {
    return;
  }

  std::reverse(a.begin(), a.end());
  std::reverse(a.begin(), a.begin() + k);
  std::reverse(a.begin() + k, a.end());
}
} // namespace reverse3_trick
#endif // REVERSE_3_TRICK_HPP
