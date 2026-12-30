#include "gtest_common.hpp"
#include "value_range_map.hpp"

TEST(ValueRangeMap, BasicAddQuery)
{
  ValueRangeMap rm;
  rm.add(1, 3, "A");

  EXPECT_EQ(rm.query(1), "A");
  EXPECT_EQ(rm.query(2), "A");
  EXPECT_EQ(rm.query(3), "A");

  EXPECT_EQ(rm.query(0), "");
  EXPECT_EQ(rm.query(4), "");

  auto ranges = rm.get_ranges();
  ASSERT_EQ(ranges.size(), 1U);
  EXPECT_EQ(std::get<0>(ranges[0]), 1);
  EXPECT_EQ(std::get<1>(ranges[0]), 3);
  EXPECT_EQ(std::get<2>(ranges[0]), "A");
}

TEST(ValueRangeMap, OverlappingAdd)
{
  ValueRangeMap rm;
  rm.add(1, 3, "A");
  rm.add(2, 5, "B");

  auto ranges = rm.get_ranges();
  ASSERT_EQ(ranges.size(), 2U);

  EXPECT_EQ(std::get<0>(ranges[0]), 1);
  EXPECT_EQ(std::get<1>(ranges[0]), 1);
  EXPECT_EQ(std::get<2>(ranges[0]), "A");

  EXPECT_EQ(std::get<0>(ranges[1]), 2);
  EXPECT_EQ(std::get<1>(ranges[1]), 5);
  EXPECT_EQ(std::get<2>(ranges[1]), "B");

  EXPECT_EQ(rm.query(1), "A");
  EXPECT_EQ(rm.query(2), "B");
  EXPECT_EQ(rm.query(4), "B");
  EXPECT_EQ(rm.query(5), "B");
  EXPECT_EQ(rm.query(6), "");
}

TEST(ValueRangeMap, AdjacentMerging)
{
  ValueRangeMap rm;
  rm.add(1, 3, "A");
  rm.add(4, 5, "A");

  auto ranges = rm.get_ranges();
  ASSERT_EQ(ranges.size(), 1U);
  EXPECT_EQ(std::get<0>(ranges[0]), 1);
  EXPECT_EQ(std::get<1>(ranges[0]), 5);
  EXPECT_EQ(std::get<2>(ranges[0]), "A");

  EXPECT_EQ(rm.query(1), "A");
  EXPECT_EQ(rm.query(5), "A");
  EXPECT_EQ(rm.query(6), "");
}

TEST(ValueRangeMap, QueryRangeTest)
{
  ValueRangeMap rm;
  rm.add(1, 5, "A");
  rm.add(10, 12, "B");

  auto [covers1, val1] = rm.query_range(1, 5);
  EXPECT_TRUE(covers1);
  EXPECT_EQ(val1, "A");

  auto [covers2, val2] = rm.query_range(2, 4);
  EXPECT_TRUE(covers2);
  EXPECT_EQ(val2, "A");

  auto [covers3, val3] = rm.query_range(6, 10);
  EXPECT_FALSE(covers3);
  EXPECT_EQ(val3, "");

  auto [covers4, val4] = rm.query_range(10, 12);
  EXPECT_TRUE(covers4);
  EXPECT_EQ(val4, "B");
}

TEST(ValueRangeMap, UpdateTest)
{
  ValueRangeMap rm;
  rm.add(1, 3, "A");
  rm.add(4, 6, "A");

  rm.update(3, 5, "B");

  auto ranges = rm.get_ranges();
  ASSERT_EQ(ranges.size(), 3U);

  EXPECT_EQ(std::get<0>(ranges[0]), 1);
  EXPECT_EQ(std::get<1>(ranges[0]), 2);
  EXPECT_EQ(std::get<2>(ranges[0]), "A");

  EXPECT_EQ(std::get<0>(ranges[1]), 3);
  EXPECT_EQ(std::get<1>(ranges[1]), 5);
  EXPECT_EQ(std::get<2>(ranges[1]), "B");

  EXPECT_EQ(std::get<0>(ranges[2]), 6);
  EXPECT_EQ(std::get<1>(ranges[2]), 6);
  EXPECT_EQ(std::get<2>(ranges[2]), "A");
}

TEST(ValueRangeMap, EqualityOperator)
{
  ValueRangeMap rm0;
  rm0.add(1, 2, "A");
  rm0.add(3, 5, "B");

  ValueRangeMap rm1;
  rm1.add(1, 3, "A");
  rm1.add(4, 6, "A");
  rm1.update(3, 5, "B");

  ValueRangeMap rm2;
  rm2.add(1, 2, "A");
  rm2.add(3, 5, "B");

  EXPECT_EQ(rm0, rm2);
  EXPECT_NE(rm0, rm1);
}

TEST(ValueRangeMap, InvalidRange)
{
  ValueRangeMap rm;

  EXPECT_THROW(rm.add(5, 4, "Bad"), std::invalid_argument);
  EXPECT_THROW(rm.update(10, 9, "Bad"), std::invalid_argument);
}

TEST(ValueRangeMap, RemoveEmptyMap)
{
  ValueRangeMap rm;
  rm.remove(5, 10);
  auto intervals = rm.get_ranges();
  EXPECT_TRUE(intervals.empty());
}

TEST(ValueRangeMap, RemovePartialCoverage)
{
  ValueRangeMap rm;
  rm.add(1, 5, "A");

  rm.remove(3, 4);
  auto intervals = rm.get_ranges();
  ASSERT_EQ(intervals.size(), 2U);

  EXPECT_EQ(std::get<0>(intervals[0]), 1);
  EXPECT_EQ(std::get<1>(intervals[0]), 2);
  EXPECT_EQ(std::get<2>(intervals[0]), "A");

  EXPECT_EQ(std::get<0>(intervals[1]), 5);
  EXPECT_EQ(std::get<1>(intervals[1]), 5);
  EXPECT_EQ(std::get<2>(intervals[1]), "A");
}

TEST(ValueRangeMap, RemoveFrontOverlap)
{
  ValueRangeMap rm;
  rm.add(1, 5, "A");
  rm.remove(1, 2);

  auto intervals = rm.get_ranges();
  ASSERT_EQ(intervals.size(), 1U);

  EXPECT_EQ(std::get<0>(intervals[0]), 3);
  EXPECT_EQ(std::get<1>(intervals[0]), 5);
  EXPECT_EQ(std::get<2>(intervals[0]), "A");
}

TEST(ValueRangeMap, RemoveEndOverlap)
{
  ValueRangeMap rm;
  rm.add(1, 5, "A");
  rm.remove(4, 5);

  auto intervals = rm.get_ranges();
  ASSERT_EQ(intervals.size(), 1U);

  EXPECT_EQ(std::get<0>(intervals[0]), 1);
  EXPECT_EQ(std::get<1>(intervals[0]), 3);
  EXPECT_EQ(std::get<2>(intervals[0]), "A");
}

TEST(ValueRangeMap, RemoveEntireInterval)
{
  ValueRangeMap rm;
  rm.add(1, 5, "A");
  rm.remove(1, 5);

  auto intervals = rm.get_ranges();
  EXPECT_TRUE(intervals.empty());
}

TEST(ValueRangeMap, RemoveMultipleIntervals)
{
  ValueRangeMap rm;
  rm.add(1, 3, "A");
  rm.add(4, 6, "B");

  rm.remove(2, 5);

  auto intervals = rm.get_ranges();
  ASSERT_EQ(intervals.size(), 2U);

  EXPECT_EQ(std::get<0>(intervals[0]), 1);
  EXPECT_EQ(std::get<1>(intervals[0]), 1);
  EXPECT_EQ(std::get<2>(intervals[0]), "A");

  EXPECT_EQ(std::get<0>(intervals[1]), 6);
  EXPECT_EQ(std::get<1>(intervals[1]), 6);
  EXPECT_EQ(std::get<2>(intervals[1]), "B");
}

TEST(ValueRangeMap, RemoveCoversAll)
{
  ValueRangeMap rm;
  rm.add(1, 2, "A");
  rm.add(3, 5, "B");
  rm.add(6, 8, "C");

  rm.remove(1, 10);

  auto intervals = rm.get_ranges();
  EXPECT_TRUE(intervals.empty());
}

int main(int argc, char** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
