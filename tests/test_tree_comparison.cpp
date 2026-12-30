#include <cstddef>
#include <deque>
#include <vector>

#include "gtest_common.hpp"
#include "tree_comparison.hpp"

using namespace tree_comparison;

namespace
{
class SubtreeTest : public ::testing::Test
{
private:
  // Appending to a deque preserves the addresses held by the child links.
  std::deque<TreeNode<int>> storage_;

protected:
  TreeNode<int>* make_node(TreeNode<int> node)
  {
    return &storage_.emplace_back(node);
  }

  TreeNode<int>* build_tree_level_order(const std::vector<int>& vals, const std::vector<bool>& is_null)
  {
    if (vals.empty() || vals.size() != is_null.size() || is_null[0])
    {
      return nullptr;
    }
    std::vector<TreeNode<int>*> nodes(vals.size(), nullptr);
    nodes[0] = make_node({vals[0]});
    for (std::size_t i = 0; i < vals.size(); ++i)
    {
      if (!nodes[i])
      {
        continue;
      }
      const auto left  = (2 * i) + 1;
      const auto right = left + 1;
      if (left < vals.size() && !is_null[left])
      {
        nodes[left]    = make_node({vals[left]});
        nodes[i]->left = nodes[left];
      }
      if (right < vals.size() && !is_null[right])
      {
        nodes[right]    = make_node({vals[right]});
        nodes[i]->right = nodes[right];
      }
    }
    return nodes[0];
  }
};

TEST_F(SubtreeTest, BasicMatchClassic)
{
  // s = [3,4,5,1,2]
  auto* s = make_node({3, make_node({4, make_node({1}), make_node({2})}), make_node({5})});

  // t = [4,1,2]
  auto* t = make_node({4, make_node({1}), make_node({2})});

  TreeSolution<int> dfs;
  EXPECT_TRUE(dfs.is_subtree(s, t));
  EXPECT_TRUE(SubtreeKMP<int>::is_subtree(s, t));
}

TEST_F(SubtreeTest, NotSubtreeDifferentStructure)
{
  // s = [3,4,5,1,2,null,null,null,null,0]
  // Build it explicitly to include the extra 0 under node 2.
  auto* s = make_node({3, make_node({4, make_node({1}), make_node({2, make_node({0}), nullptr})}), make_node({5})});

  // t = [4,1,2] (no extra 0)
  auto* t = make_node({4, make_node({1}), make_node({2})});

  TreeSolution<int> dfs;
  EXPECT_FALSE(dfs.is_subtree(s, t));
  EXPECT_FALSE(SubtreeKMP<int>::is_subtree(s, t));
}

TEST_F(SubtreeTest, SubtreeIsWholeTree)
{
  auto* s = make_node({1, make_node({2}), make_node({3})});

  auto* t = make_node({1, make_node({2}), make_node({3})});

  TreeSolution<int> dfs;
  EXPECT_TRUE(dfs.is_subtree(s, t));
  EXPECT_TRUE(SubtreeKMP<int>::is_subtree(s, t));
}

TEST_F(SubtreeTest, SubtreeAtDeepRight)
{
  auto* s = make_node({1, nullptr, make_node({2, nullptr, make_node({3, nullptr, make_node({4})})})});

  auto* t = make_node({3, nullptr, make_node({4})});

  TreeSolution<int> dfs;
  EXPECT_TRUE(dfs.is_subtree(s, t));
  EXPECT_TRUE(SubtreeKMP<int>::is_subtree(s, t));
}

TEST_F(SubtreeTest, SameValuesButWrongShape)
{
  auto* s = make_node({1, make_node({2, make_node({3}), nullptr}), nullptr});

  auto* t = make_node({2, nullptr, make_node({3})});

  TreeSolution<int> dfs;
  EXPECT_FALSE(dfs.is_subtree(s, t));
  EXPECT_FALSE(SubtreeKMP<int>::is_subtree(s, t));
}

TEST_F(SubtreeTest, SingleNodeMatch)
{
  auto* s = make_node({10, make_node({5}), make_node({15})});

  auto* t = make_node({15});

  TreeSolution<int> dfs;
  EXPECT_TRUE(dfs.is_subtree(s, t));
  EXPECT_TRUE(SubtreeKMP<int>::is_subtree(s, t));
}

TEST_F(SubtreeTest, SingleNodeNoMatch)
{
  auto* s = make_node({10, make_node({5}), make_node({15})});

  auto* t = make_node({42});

  TreeSolution<int> dfs;
  EXPECT_FALSE(dfs.is_subtree(s, t));
  EXPECT_FALSE(SubtreeKMP<int>::is_subtree(s, t));
}

TEST_F(SubtreeTest, BothImplementationsAgreeOnVariousTrees)
{
  // A couple of level-order test cases to cross-check.
  // Case 1:
  // s = [8,3,10,1,6,null,14,null,null,4,7,null,null,13]
  // t = [6,4,7]
  {
    // 13 belongs at index 13, the left child of 14 at index 6.
    std::vector<int> svals  = {8, 3, 10, 1, 6, 0, 14, 0, 0, 4, 7, 0, 0, 13};
    std::vector<bool> snull = {
      false,
      false,
      false,
      false,
      false,
      true,
      false,
      true,
      true,
      false,
      false,
      true,
      true,
      false,
    };
    auto* s = build_tree_level_order(svals, snull);

    auto* t = make_node({6, make_node({4}), make_node({7})});

    TreeSolution<int> dfs;
    bool a = dfs.is_subtree(s, t);
    bool b = SubtreeKMP<int>::is_subtree(s, t);
    EXPECT_EQ(a, b);
    EXPECT_TRUE(a);
  }

  // Case 2: t not present
  {
    auto* s = make_node({2, make_node({1}), make_node({3})});
    auto* t = make_node({1, make_node({3}), nullptr});

    TreeSolution<int> dfs;
    bool a = dfs.is_subtree(s, t);
    bool b = SubtreeKMP<int>::is_subtree(s, t);
    EXPECT_EQ(a, b);
    EXPECT_FALSE(a);
  }
}
} // namespace
