#include "deep_clone_ll.hpp"
#include "gtest_common.hpp"

TEST(DeepCloneLL, DeepCloneLLTests)
{
  DeepCloneLL::Node* head = new DeepCloneLL::Node(1);
  head->next              = new DeepCloneLL::Node(2);
  head->next->next        = new DeepCloneLL::Node(3);

  head->random             = head->next->next; // 1's random -> 3
  head->next->random       = head; // 2's random -> 1
  head->next->next->random = head->next; // 3's random -> 2

  DeepCloneLL deep_clone;
  DeepCloneLL::Node* cloned_head = deep_clone.deep_clone(head);

  EXPECT_NE(cloned_head, head);
  EXPECT_EQ(cloned_head->val, head->val);

  EXPECT_NE(cloned_head->random, head->random);

  EXPECT_NE(cloned_head->next, head->next);
  EXPECT_EQ(cloned_head->next->val, head->next->val);

  EXPECT_NE(cloned_head->random, nullptr);
  EXPECT_EQ(cloned_head->random->val, head->random->val);

  delete head->next->next;
  delete head->next;
  delete head;

  delete cloned_head->next->next;
  delete cloned_head->next;
  delete cloned_head;
}
