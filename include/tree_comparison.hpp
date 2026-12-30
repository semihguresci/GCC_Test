#ifndef TREE_COMPARISON_HPP
#define TREE_COMPARISON_HPP
/*
Given two non-empty binary trees s and t, check whether tree t has exactly the
same structure and node values with a subtree of s. A subtree of s is a tree
consists of a node in s and all of this node's descendants. The tree s could
also be considered as a subtree of itself.
*/

#include <cstddef>
#include <sstream>
#include <string>
#include <vector>

namespace tree_comparison
{
template <typename T>
struct TreeNode
{
  T val;
  TreeNode* left  = nullptr;
  TreeNode* right = nullptr;
};

template <typename T>
class TreeSolution
{
private:
  bool is_same(TreeNode<T>* a, TreeNode<T>* b)
  {
    if (!a && !b)
    {
      return true;
    }
    if (!a || !b)
    {
      return false;
    }
    if (a->val != b->val)
    {
      return false;
    }
    return is_same(a->left, b->left) && is_same(a->right, b->right);
  }

public:
  bool is_subtree(TreeNode<T>* s, TreeNode<T>* t)
  {
    if (!s)
    {
      return false;
    }
    if (is_same(s, t))
    {
      return true;
    }
    return is_subtree(s->left, t) || is_subtree(s->right, t);
  }
};

template <typename T>
class SubtreeKMP
{
private:
  static std::string to_token(const T& value)
  {
    std::ostringstream oss;
    oss << value;
    return "^" + oss.str(); // Prefix to avoid ambiguity
  }

  static void serialize(TreeNode<T>* node, std::vector<std::string>& out)
  {
    if (!node)
    {
      out.emplace_back("#"); // null marker (structure-preserving)
      return;
    }
    out.push_back(to_token(node->val));
    serialize(node->left, out);
    serialize(node->right, out);
  }

  static std::vector<std::size_t> build_pi(const std::vector<std::string>& pat)
  {
    std::vector<std::size_t> pi(pat.size(), 0);
    std::size_t j = 0;
    for (std::size_t i = 1; i < pat.size(); ++i)
    {
      while (j > 0 && pat[i] != pat[j])
      {
        j = pi[j - 1];
      }
      if (pat[i] == pat[j])
      {
        pi[i] = ++j;
      }
    }
    return pi;
  }

public:
  static bool is_subtree(TreeNode<T>* s, TreeNode<T>* t)
  {
    if (!s || !t)
    {
      return false;
    }
    std::vector<std::string> text;
    std::vector<std::string> pat;
    serialize(s, text);
    serialize(t, pat);
    if (pat.size() > text.size())
    {
      return false;
    }

    // KMP scans the serialized tree once, including null markers for shape.
    auto pi       = build_pi(pat);
    std::size_t j = 0;
    for (const auto& token : text)
    {
      while (j > 0 && token != pat[j])
      {
        j = pi[j - 1];
      }
      if (token == pat[j])
      {
        ++j;
        if (j == pat.size())
        {
          return true;
        }
      }
    }
    return false;
  }
};
} // namespace tree_comparison

#endif // TREE_COMPARISON_HPP
