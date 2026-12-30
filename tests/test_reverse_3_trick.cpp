#include "gtest_common.hpp"
#include "reverse_3_trick.hpp"

using namespace reverse3_trick;

TEST(Reverse3Trick, Reverse3TrickTest)
{
  std::vector<int> vec      = {1, 2, 3, 4, 5, 6, 7};
  std::vector<int> expected = {5, 6, 7, 1, 2, 3, 4};
  reverse3_trick::rotate_right(vec, 3);

  EXPECT_EQ(vec, expected);
}
