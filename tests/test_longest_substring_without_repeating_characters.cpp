#include "gtest_common.hpp"
#include "longest_substring_without_repeating_characters.hpp"

using namespace longest_substring_without_repeating_characters;

TEST(LongestSubstringTest, EmptyString)
{
  EXPECT_EQ(length_of_longest_substring(""), 0);
}

TEST(LongestSubstringTest, AllUniqueCharacters)
{
  EXPECT_EQ(length_of_longest_substring("abcde"), 5);
}

TEST(LongestSubstringTest, AllSameCharacters)
{
  EXPECT_EQ(length_of_longest_substring("aaaaa"), 1);
}

TEST(LongestSubstringTest, RepeatedCharacters)
{
  EXPECT_EQ(length_of_longest_substring("abcabcbb"), 3);
}

TEST(LongestSubstringTest, SubstringInMiddle)
{
  EXPECT_EQ(length_of_longest_substring("pwwkew"), 3);
}

TEST(LongestSubstringTest, SingleCharacter)
{
  EXPECT_EQ(length_of_longest_substring("a"), 1);
}

TEST(LongestSubstringTest, TwoCharactersSame)
{
  EXPECT_EQ(length_of_longest_substring("aa"), 1);
}

TEST(LongestSubstringTest, TwoCharactersDifferent)
{
  EXPECT_EQ(length_of_longest_substring("ab"), 2);
}

TEST(LongestSubstringTest, LongStringWithRepeats)
{
  EXPECT_EQ(length_of_longest_substring("abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"), 26);
}

TEST(LongestSubstringTest, MixedCaseCharacters)
{
  EXPECT_EQ(length_of_longest_substring("aAbBcCdD"), 8);
}

TEST(LongestSubstringTest, WithSpaces)
{
  EXPECT_EQ(length_of_longest_substring("a b c d e"), 3);
  EXPECT_EQ(length_of_longest_substring("   "), 1);

  EXPECT_EQ(length_of_longest_substring("a\tb\nc"), 5);

  EXPECT_EQ(length_of_longest_substring("  abc  "), 4);

  EXPECT_EQ(length_of_longest_substring("a bc  de"), 4);

  EXPECT_EQ(length_of_longest_substring("a b a b"), 3);

  EXPECT_EQ(length_of_longest_substring("x\tx\ty"), 3);
}

TEST(LongestSubstringTest, SpecialCharacters)
{
  EXPECT_EQ(length_of_longest_substring("!@#$%^&*()"), 10);
}

TEST(LongestSubstringTest, RepeatedPattern)
{
  EXPECT_EQ(length_of_longest_substring("ababababab"), 2);
}

TEST(LongestSubstringTest, LongNonRepeatingSubstringAtEnd)
{
  EXPECT_EQ(length_of_longest_substring("abcdeffghijklm"), 8);
}

int main(int argc, char** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
