#include "gtest_common.hpp"
#include "range_map.hpp"

TEST(RangeMap, AddRangeTest)
{
  RangeMap rm;
  rm.add_range(10, 20);
  std::vector<std::pair<int, int>> range;
  range = {{10, 20}};
  EXPECT_EQ(rm.get_ranges(), range);

  rm.add_range(15, 25);
  range = {{10, 25}};
  EXPECT_EQ(rm.get_ranges(), range);

  rm.add_range(30, 40);
  range = {{10, 25}, {30, 40}};
  EXPECT_EQ(rm.get_ranges(), range);

  rm.add_range(5, 12);
  range = {{5, 25}, {30, 40}};
  EXPECT_EQ(rm.get_ranges(), range);

  rm.add_range(38, 45);
  range = {{5, 25}, {30, 45}};
  EXPECT_EQ(rm.get_ranges(), range);

  rm.add_range(25, 32);
  range = {{5, 45}};
  EXPECT_EQ(rm.get_ranges(), range);

  rm.add_range(46, 50);
  range = {{5, 50}};
  EXPECT_EQ(rm.get_ranges(), range);
}

TEST(RangeMap, RemoveRangeTest1)
{
  RangeMap rm;
  rm.add_range(10, 20);
  rm.remove_range(12, 18);
  std::vector<std::pair<int, int>> range = {{10, 12}, {18, 20}};
  EXPECT_EQ(rm.get_ranges(), range);
}

TEST(RangeMap, RemoveRangeTest2)
{
  RangeMap rm;
  std::vector<std::pair<int, int>> range;
  rm.add_range(5, 25);
  rm.remove_range(10, 20);
  range = {{5, 10}, {20, 25}};
  EXPECT_EQ(rm.get_ranges(), range);
}

TEST(RangeMap, RemoveRangeTest3)
{
  RangeMap rm;
  std::vector<std::pair<int, int>> range;
  rm.add_range(10, 20);
  rm.add_range(25, 35);
  rm.remove_range(12, 30);
  range = {{10, 12}, {30, 35}};
  EXPECT_EQ(rm.get_ranges(), range);
}

TEST(RangeMap, RemoveRangeTest4)
{
  RangeMap rm;
  std::vector<std::pair<int, int>> range;
  rm.add_range(10, 20);
  rm.remove_range(5, 25);
  range = {};
  EXPECT_EQ(rm.get_ranges(), range);
}

TEST(RangeMap, RemoveRangeTest5)
{
  RangeMap rm;
  std::vector<std::pair<int, int>> range;
  rm.add_range(1, 5);
  rm.add_range(6, 10);
  rm.add_range(11, 15);
  rm.remove_range(3, 8);
  range = {{1, 3}, {8, 15}};
  EXPECT_EQ(rm.get_ranges(), range);
}

TEST(RangeMap, QueryRanges)
{
  RangeMap rm;
  rm.add_range(10, 20);

  EXPECT_TRUE(rm.query_range(12, 18));
  EXPECT_FALSE(rm.query_range(10, 20));

  EXPECT_FALSE(rm.query_range(5, 15));
  EXPECT_FALSE(rm.query_range(9, 20));
  EXPECT_FALSE(rm.query_range(9, 19));
  EXPECT_FALSE(rm.query_range(10, 21));

  rm.add_range(25, 35);
  EXPECT_TRUE(rm.query_range(12, 18));
  EXPECT_TRUE(rm.query_range(27, 30));
  EXPECT_FALSE(rm.query_range(18, 27));
}

TEST(RangeMap, TestEquity)
{
  RangeMap rm0;
  rm0.add_range(25, 35);
  rm0.add_range(10, 20);

  RangeMap rm1;
  rm1.add_range(25, 35);
  rm1.add_range(10, 20);

  EXPECT_EQ(rm0.get_ranges(), rm1.get_ranges());

  RangeMap rm2;
  rm2.add_range(10, 20);
  rm2.add_range(25, 35);

  EXPECT_EQ(rm1.get_ranges(), rm2.get_ranges());

  RangeMap rm3;
  std::vector<std::pair<int, int>> range;
  EXPECT_EQ(rm3.get_ranges(), range);

  EXPECT_NE(rm3.get_ranges(), rm2.get_ranges());
}

TEST(RangeMap, InvalidRange)
{
  RangeMap rm;

  EXPECT_THROW(rm.add_range(20, 10), std::invalid_argument);
  EXPECT_THROW(rm.remove_range(20, 10), std::invalid_argument);
  EXPECT_THROW(rm.query_range(20, 10), std::invalid_argument);
}

int main(int argc, char** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
