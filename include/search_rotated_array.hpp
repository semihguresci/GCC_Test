#ifndef SEARCH_ROTATED_ARRAY_HPP
#define SEARCH_ROTATED_ARRAY_HPP

#include <cmath>
#include <concepts>
#include <limits>
#include <optional>
#include <type_traits>
#include <vector>

template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <Numeric T>
auto is_equal(T a, T b)
{
  constexpr bool IS_INTEGRAL = std::integral<T>;
  T epsilon = IS_INTEGRAL ? static_cast<T>(1) : std::numeric_limits<T>::epsilon() * std::max(std::abs(a), std::abs(b));
  return std::abs(a - b) < epsilon;
}

template <typename Container>
  requires Numeric<typename Container::value_type>
auto search_rotated_array(const Container& nums, typename Container::value_type target) -> std::optional<std::ptrdiff_t>
{
  if (nums.empty())
  {
    return std::nullopt;
  }

  std::ptrdiff_t left  = 0;
  std::ptrdiff_t right = nums.size() - 1;

  while (left <= right)
  {
    std::ptrdiff_t mid = left + ((right - left) / 2);

    if (is_equal(nums[left], target))
    {
      return left;
    }
    if (is_equal(nums[mid], target))
    {
      return mid;
    }
    if (is_equal(nums[right], target))
    {
      return right;
    }

    if (is_equal(nums[left], nums[mid]))
    {
      ++left;
      continue;
    }

    if (is_equal(nums[mid], nums[right]))
    {
      --right;
      continue;
    }

    if (nums[left] <= nums[mid])
    {
      if (nums[left] <= target && target < nums[mid])
      {
        right = mid - 1;
      }
      else
      {
        left = mid + 1;
      }
    }
    else
    {
      if (nums[mid] < target && target <= nums[right])
      {
        left = mid + 1;
      }
      else
      {
        right = mid - 1;
      }
    }
  }
  return std::nullopt;
}
#endif // SEARCH_ROTATED_ARRAY_HPP
