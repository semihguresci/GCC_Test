#include <initializer_list>
#include <memory>
#include <vector>

#include "add_two_numbers.hpp"
#include "gtest_common.hpp"

using namespace add_two_numbers_ll;

template <typename T>
class AddTwoNumbersTest : public ::testing::Test
{
protected:
  static void check_sum(std::initializer_list<T> first, std::initializer_list<T> second, const std::vector<T>& expected)
  {
    std::unique_ptr<ListNode<T>> lhs(make_list<T>(first));
    std::unique_ptr<ListNode<T>> rhs(make_list<T>(second));
    std::unique_ptr<ListNode<T>> result(add_two_numbers(lhs.get(), rhs.get()));
    if (expected.empty())
    {
      EXPECT_EQ(result, nullptr);
    }
    EXPECT_EQ(list_to_vector(result.get()), expected);
  }
};

using TestTypes = ::testing::Types<int, long, unsigned int>;
TYPED_TEST_SUITE(AddTwoNumbersTest, TestTypes);

TYPED_TEST(AddTwoNumbersTest, BasicAddition)
{
  this->check_sum({2, 4, 3}, {5, 6, 4}, {7, 0, 8});
}

TYPED_TEST(AddTwoNumbersTest, UnequalLengthLists)
{
  this->check_sum({9, 9, 9, 9}, {1}, {0, 0, 0, 0, 1});
}

TYPED_TEST(AddTwoNumbersTest, EmptyLists)
{
  this->check_sum({}, {}, {});
}

TYPED_TEST(AddTwoNumbersTest, OneEmptyList)
{
  this->check_sum({1, 2, 3}, {}, {1, 2, 3});
}

TYPED_TEST(AddTwoNumbersTest, AddZero)
{
  this->check_sum({1, 2, 3}, {0}, {1, 2, 3});
}

TYPED_TEST(AddTwoNumbersTest, CarryPropagation)
{
  this->check_sum({9, 9}, {1}, {0, 0, 1});
}

TYPED_TEST(AddTwoNumbersTest, LargeNumbers)
{
  this->check_sum({9, 9, 9, 9, 9, 9, 9}, {1}, {0, 0, 0, 0, 0, 0, 0, 1});
}

TEST(AddTwoNumbersSpecificTest, UnsignedOverflow)
{
  ListNode<unsigned int> l1(255);
  ListNode<unsigned int> l2(1);
  std::unique_ptr<ListNode<unsigned int>> result(add_two_numbers(&l1, &l2));
  EXPECT_EQ(list_to_vector(result.get()), std::vector<unsigned int>({6, 5, 2}));
}

int main(int argc, char** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
