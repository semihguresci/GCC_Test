#ifndef VALIDATE_BTS_IN_ORDER_HPP
#define VALIDATE_BTS_IN_ORDER_HPP

#include <limits>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

template <typename T>
struct TreeNode
{
  T val;
  std::unique_ptr<TreeNode> left;
  std::unique_ptr<TreeNode> right;

  explicit TreeNode(T x)
      : val(std::move_if_noexcept(x))
      , left(nullptr)
      , right(nullptr)
  {}
};

template <typename T>
auto create_node(T val) -> std::unique_ptr<TreeNode<T>>
{
  return std::make_unique<TreeNode<T>>(std::move_if_noexcept(val));
}

template <typename T>
auto check_valid_bst(const std::unique_ptr<TreeNode<T>>& root, const T& min, const T& max) -> bool
{
  if (!root)
  {
    return true;
  }
  if (root->val <= min || root->val >= max)
  {
    return false;
  }
  return check_valid_bst(root->left, min, root->val) && check_valid_bst(root->right, root->val, max);
}

template <typename T>
std::enable_if<std::is_arithmetic<T>::value, bool>::type is_valid_bst(const std::unique_ptr<TreeNode<T>>& root)
{
  return check_valid_bst<T>(root, std::numeric_limits<T>::min(), std::numeric_limits<T>::max());
}

template <typename T>
std::enable_if<std::is_same<T, std::string>::value, bool>::type is_valid_bst(const std::unique_ptr<TreeNode<T>>& root)
{
  return check_valid_bst<T>(root, std::string(""), std::string(1, '\xff'));
}

#endif // VALIDATE_BTS_IN_ORDER_HPP
