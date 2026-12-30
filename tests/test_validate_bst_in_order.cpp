#include "gtest_common.hpp"
#include "validate_bst_in_order.hpp"

TEST(ValidateBTSInOrder, Empty)
{
  std::unique_ptr<TreeNode<int>> root = nullptr;
  auto result                         = is_valid_bst(root);
  EXPECT_EQ(result, true);
}

TEST(ValidateBTSInOrder, SingleNode)
{
  auto root   = create_node(1);
  auto result = is_valid_bst(root);
  EXPECT_EQ(result, true);
}

TEST(ValidateBTSInOrder, ValidBST)
{
  auto root   = create_node(2);
  root->left  = create_node(1);
  root->right = create_node(3);
  auto result = is_valid_bst(root);
  EXPECT_EQ(result, true);
}

TEST(ValidateBTSInOrder, InvalidBST)
{
  auto root          = create_node(5);
  root->left         = create_node(1);
  root->right        = create_node(4);
  root->right->left  = create_node(3);
  root->right->right = create_node(6);

  auto result = is_valid_bst(root);
  EXPECT_EQ(result, false);
}

TEST(ValidateBTSInOrder, DublicateLeftInvalidBST)
{
  auto root   = create_node(2);
  root->left  = create_node(2);
  root->right = create_node(3);
  auto result = is_valid_bst(root);
  EXPECT_EQ(result, false);
}

TEST(ValidateBTSInOrder, DublicateRightInvalidBST)
{
  auto root   = create_node(2);
  root->left  = create_node(1);
  root->right = create_node(2);
  auto result = is_valid_bst(root);
  EXPECT_EQ(result, false);
}

TEST(ValidateBTSInOrder, ComplexValidBST)
{
  auto root         = create_node(10);
  root->left        = create_node(5);
  root->left->left  = create_node(2);
  root->left->right = create_node(7);

  root->right        = create_node(15);
  root->right->left  = create_node(12);
  root->right->right = create_node(20);

  auto result = is_valid_bst(root);
  EXPECT_EQ(result, true);
}

TEST(ValidateBTSInOrder, ComplexInvalidBST)
{
  auto root         = create_node(10);
  root->left        = create_node(5);
  root->left->left  = create_node(2);
  root->left->right = create_node(7);

  root->right        = create_node(15);
  root->right->left  = create_node(9);
  root->right->right = create_node(20);

  auto result = is_valid_bst(root);
  EXPECT_EQ(result, false);
}

TEST(ValidateBTSInOrder, NagativeValuesBST)
{
  auto root   = create_node(-10);
  root->left  = create_node(-20);
  root->right = create_node(0);
  auto result = is_valid_bst(root);
  EXPECT_EQ(result, true);
}

TEST(ValidateBTSInOrder, InvalidNagativeValuesBST)
{
  auto root   = create_node(-10);
  root->left  = create_node(0);
  root->right = create_node(-20);
  auto result = is_valid_bst(root);
  EXPECT_EQ(result, false);
}

TEST(ValidateBTSInOrder, LargeValuesBST)
{
  auto root   = create_node(1000000000);
  root->left  = create_node(1000000000 - 1);
  root->right = create_node(1000000000 + 1);
  auto result = is_valid_bst(root);
  EXPECT_EQ(result, true);
}

TEST(ValidateBTSInOrder, InvalidLargeValuesBST)
{
  auto root   = create_node(1000000000);
  root->left  = create_node(1000000000 + 1);
  root->right = create_node(1000000000 - 1);
  auto result = is_valid_bst(root);
  EXPECT_EQ(result, false);
}

TEST(ValidateBTSInOrder, FloatingPoint)
{
  auto root   = create_node<double>(10.5);
  root->left  = create_node<double>(5.5);
  root->right = create_node<double>(20.6);
  auto result = is_valid_bst(root);
  EXPECT_EQ(result, true);
}

TEST(ValidateBTSInOrder, InvalidFloatingPoint)
{
  auto root   = create_node<double>(10.5);
  root->left  = create_node<double>(50.5);
  root->right = create_node<double>(20.6);
  auto result = is_valid_bst<double>(root);
  EXPECT_EQ(result, false);
}

TEST(ValidateBTSInOrder, Text)
{
  auto root   = create_node<std::string>("Dog");
  root->left  = create_node<std::string>("Cat");
  root->right = create_node<std::string>("Elephant");
  auto result = is_valid_bst<std::string>(root);
  EXPECT_EQ(result, true);
}

TEST(ValidateBTSInOrder, InvalidText)
{
  auto root   = create_node<std::string>("Dog");
  root->left  = create_node<std::string>("Elephant");
  root->right = create_node<std::string>("Cat");
  auto result = is_valid_bst<std::string>(root);
  EXPECT_EQ(result, false);
}

int main(int argc, char** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
