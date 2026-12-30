#ifndef ADD_TWO_NUMBERS_LL_HPP
#define ADD_TWO_NUMBERS_LL_HPP
/**
* Add Two Numbers (Linked List)
* Problem:
* You are given two non-empty linked lists representing two non-negative integers.
* The digits are stored in reverse order, and each node contains a single digit.
* Add the two numbers and return the sum as a linked list.
*/

#include <initializer_list>
#include <utility>
#include <vector>
namespace add_two_numbers_ll
{
template <typename T>
struct ListNode
{
  T val;
  ListNode* next;
  explicit ListNode(T x)
      : val(x)
      , next(nullptr)
  {}
  ListNode(const ListNode&)            = delete;
  ListNode& operator=(const ListNode&) = delete;
  ListNode(ListNode&&)                 = delete;
  ListNode& operator=(ListNode&&)      = delete;

  ~ListNode()
  {
    // Detach each successor before deleting it to bound the call stack.
    while (next)
    {
      auto* node = next;
      next       = std::exchange(node->next, nullptr);
      delete node;
    }
  }
};
template <typename T>
inline auto add_two_numbers(ListNode<T>* l1, ListNode<T>* l2) -> ListNode<T>*
{
  if (!l1 && !l2)
  {
    return nullptr;
  }

  // The stack sentinel owns the partial result until it is handed to the caller.
  ListNode<T> dummy{T(0)};
  auto* current = &dummy;
  T carry       = T(0);

  while (l1 || l2 || carry)
  {
    T sum = carry;
    if (l1)
    {
      sum += l1->val;
      l1 = l1->next;
    }
    if (l2)
    {
      sum += l2->val;
      l2 = l2->next;
    }
    carry         = sum / 10;
    current->next = new ListNode<T>(sum % 10);
    current       = current->next;
  }
  return std::exchange(dummy.next, nullptr);
}

template <typename T>
std::vector<T> list_to_vector(ListNode<T>* head)
{
  std::vector<T> result;
  while (head)
  {
    result.push_back(head->val);
    head = head->next;
  }
  return result;
}

template <typename T>
ListNode<T>* make_list(std::initializer_list<T> vals)
{
  ListNode<T> dummy{T(0)};
  auto* current = &dummy;
  for (auto v : vals)
  {
    current->next = new ListNode<T>(v);
    current       = current->next;
  }
  return std::exchange(dummy.next, nullptr);
}

template <typename T>
void delete_list(ListNode<T>* head)
{
  delete head;
}
} // namespace add_two_numbers_ll
#endif //! ADD_TWO_NUMBERS_LL_HPP
