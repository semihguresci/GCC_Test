#include <string_view>

#include "GTestCommon.hpp"
#include "ValidPharantesis.hpp"

// Test valid cases
TEST(IsValidPharantesis, ValidCases)
{
  EXPECT_TRUE(is_valid_parentheses(""));
  EXPECT_TRUE(is_valid_parentheses("()"));
  EXPECT_TRUE(is_valid_parentheses("()[]{}"));
  EXPECT_TRUE(is_valid_parentheses("({[]})"));
  EXPECT_TRUE(is_valid_parentheses("(([]){})"));
}

// Test invalid cases
TEST(IsValidPharantesis, InvalidCases)
{
  EXPECT_FALSE(is_valid_parentheses("("));
  EXPECT_FALSE(is_valid_parentheses(")"));
  EXPECT_FALSE(is_valid_parentheses("(]"));
  EXPECT_FALSE(is_valid_parentheses("([)]"));
  EXPECT_FALSE(is_valid_parentheses("())"));
  EXPECT_FALSE(is_valid_parentheses("(()"));
  EXPECT_FALSE(is_valid_parentheses("{"));
  EXPECT_FALSE(is_valid_parentheses("}"));
}

// Test edge cases
TEST(IsValidPharantesis, EdgeCases)
{
  EXPECT_TRUE(is_valid_parentheses(""));
  EXPECT_FALSE(is_valid_parentheses(" "));
  EXPECT_FALSE(is_valid_parentheses("( )"));
  EXPECT_FALSE(is_valid_parentheses("([]){"));
}
int main(int argc, char** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
