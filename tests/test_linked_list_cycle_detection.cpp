#include <string>
#include <vector>

#include "gtest_common.hpp"
#include "linked_list_cycle_detection.hpp"

using namespace linked_list_cycle_detection;

namespace
{
template <typename T>
auto make_owned_list(const std::vector<T>& values)
{
  return ListOwner<T>(vector_to_list(values), &delete_list<T>);
}
} // namespace

TEST(CycleDetectionTest, EmptyList)
{
  ListNode<int>* empty_list = nullptr;
  EXPECT_FALSE(has_cycle(empty_list));
}

TEST(CycleDetectionTest, SingleNodeNoCycle)
{
  auto list = make_owned_list(std::vector<int>{1});
  EXPECT_FALSE(has_cycle(list.get()));
}

TEST(CycleDetectionTest, SingleNodeSelfCycle)
{
  auto list = make_owned_list(std::vector<int>{1});
  create_cycle(list.get(), 0);
  EXPECT_TRUE(has_cycle(list.get()));
}

TEST(CycleDetectionTest, TwoNodesNoCycle)
{
  auto list = make_owned_list(std::vector<int>{1, 2});
  EXPECT_FALSE(has_cycle(list.get()));
}

TEST(CycleDetectionTest, TwoNodesWithCycle)
{
  auto list = make_owned_list(std::vector<int>{1, 2});
  create_cycle(list.get(), 0);
  EXPECT_TRUE(has_cycle(list.get()));
}

TEST(CycleDetectionTest, LongListNoCycle)
{
  auto list = make_owned_list(std::vector<int>{1, 2, 3, 4, 5});
  EXPECT_FALSE(has_cycle(list.get()));
}

TEST(CycleDetectionTest, LongListWithCycle)
{
  auto list = make_owned_list(std::vector<int>{1, 2, 3, 4, 5});
  create_cycle(list.get(), 2);
  EXPECT_TRUE(has_cycle(list.get()));
}

TEST(CycleDetectionTest, CycleAtBeginning)
{
  auto list = make_owned_list(std::vector<int>{1, 2, 3});
  create_cycle(list.get(), 0);
  EXPECT_TRUE(has_cycle(list.get()));
}

TEST(CycleDetectionTest, CycleAtEnd)
{
  auto list = make_owned_list(std::vector<int>{1, 2, 3});
  create_cycle(list.get(), 2);
  EXPECT_TRUE(has_cycle(list.get()));
}

TEST(CycleDetectionTest, CustomTypeNoCycle)
{
  struct Person
  {
    std::string name;
    int age;
  };

  auto list = make_owned_list(std::vector<Person>{{"Alice", 30}, {"Bob", 25}});
  EXPECT_FALSE(has_cycle(list.get()));
}

int main(int argc, char** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
