#include "gtest_common.hpp"
#include "search_rotated_array.hpp"

TEST(SearchRotatedArray, EmptyInteger)
{
  std::vector<int> nums = {};

  EXPECT_FALSE(search_rotated_array(nums, 2).has_value());
}

TEST(SearchRotatedArray, SingleInteger)
{
  std::vector<int> nums = {1};

  EXPECT_EQ(search_rotated_array(nums, 1), 0);

  EXPECT_FALSE(search_rotated_array(nums, 2).has_value());
}

TEST(SearchRotatedArray, SortedIntegerVector)
{
  std::vector<int> nums = {1, 2, 3, 4, 5, 6, 7};

  EXPECT_EQ(search_rotated_array(nums, 1), 0);
  EXPECT_EQ(search_rotated_array(nums, 3), 2);
  EXPECT_EQ(search_rotated_array(nums, 7), 6);

  EXPECT_FALSE(search_rotated_array(nums, 8).has_value());
}

TEST(SearchRotatedArray, SameIntegerVector)
{
  std::vector<int> nums = {2, 2, 2, 2, 2, 2, 2};

  EXPECT_EQ(search_rotated_array(nums, 2), 0);

  EXPECT_FALSE(search_rotated_array(nums, 8).has_value());
}

TEST(SearchRotatedArray, RotatedIntegerVector)
{
  std::vector<int> nums = {4, 5, 6, 7, 1, 2, 3};

  EXPECT_EQ(search_rotated_array(nums, 2), 5);
  EXPECT_EQ(search_rotated_array(nums, 7), 3);
  EXPECT_EQ(search_rotated_array(nums, 4), 0);

  EXPECT_FALSE(search_rotated_array(nums, 8).has_value());
}

TEST(SearchRotatedArray, RotatedFloatingVector)
{
  std::vector<double> nums = {4.5, 5.5, 6.5, 7.5, 1.5, 2.5, 3.5};

  EXPECT_EQ(search_rotated_array(nums, 2.5), 5);
  EXPECT_EQ(search_rotated_array(nums, 7.5), 3);
  EXPECT_EQ(search_rotated_array(nums, 4.5), 0);

  EXPECT_FALSE(search_rotated_array(nums, 8.5).has_value());
}

TEST(SearchRotatedArray, RotatedDublicateValues)
{
  std::vector<int> nums = {2, 5, 6, 0, 0, 1, 2};

  EXPECT_EQ(search_rotated_array(nums, 0), 3);
  EXPECT_EQ(search_rotated_array(nums, 2), 0);

  EXPECT_FALSE(search_rotated_array(nums, 3).has_value());
}

int main(int argc, char** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
