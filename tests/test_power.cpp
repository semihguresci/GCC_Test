#include "gtest_common.hpp"
#include "power.hpp"

TEST(Power, PowerTests)
{
  int base1     = 2;
  int exponent1 = 0;
  int result1   = 1;
  int base2     = 2;
  int exponent2 = 10;
  int result2   = 1024;
  int base3     = 3;
  int exponent3 = 3;
  int result3   = 27;
  int base4     = 5;
  int exponent4 = 5;
  int result4   = 3125;
  int base5     = 0;
  int exponent5 = 10;
  int result5   = 0;
  int base6     = 10;
  int exponent6 = 1;
  int result6   = 10;
  int base7     = 2;
  int exponent7 = 16;
  int result7   = 65536;
  int base8     = -2;
  int exponent8 = 3;
  int result8   = -8;
  int base9     = -2;
  int exponent9 = 4;
  int result9   = 16;

  EXPECT_EQ(power_iterative(base1, exponent1), result1);
  EXPECT_EQ(power_iterative(base2, exponent2), result2);
  EXPECT_EQ(power_iterative(base3, exponent3), result3);
  EXPECT_EQ(power_iterative(base4, exponent4), result4);
  EXPECT_EQ(power_iterative(base5, exponent5), result5);
  EXPECT_EQ(power_iterative(base6, exponent6), result6);
  EXPECT_EQ(power_iterative(base7, exponent7), result7);
  EXPECT_EQ(power_iterative(base8, exponent8), result8);
  EXPECT_EQ(power_iterative(base9, exponent9), result9);

  EXPECT_EQ(power_recursive(base1, exponent1), result1);
  EXPECT_EQ(power_recursive(base2, exponent2), result2);
  EXPECT_EQ(power_recursive(base3, exponent3), result3);
  EXPECT_EQ(power_recursive(base4, exponent4), result4);
  EXPECT_EQ(power_recursive(base5, exponent5), result5);
  EXPECT_EQ(power_recursive(base6, exponent6), result6);
  EXPECT_EQ(power_recursive(base7, exponent7), result7);
  EXPECT_EQ(power_recursive(base8, exponent8), result8);
  EXPECT_EQ(power_recursive(base9, exponent9), result9);

  EXPECT_EQ(power_bitwise(base1, exponent1), result1);
  EXPECT_EQ(power_bitwise(base2, exponent2), result2);
  EXPECT_EQ(power_bitwise(base3, exponent3), result3);
  EXPECT_EQ(power_bitwise(base4, exponent4), result4);
  EXPECT_EQ(power_bitwise(base5, exponent5), result5);
  EXPECT_EQ(power_bitwise(base6, exponent6), result6);
  EXPECT_EQ(power_bitwise(base7, exponent7), result7);
  EXPECT_EQ(power_bitwise(base8, exponent8), result8);
  EXPECT_EQ(power_bitwise(base9, exponent9), result9);
}

int main(int argc, char** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
