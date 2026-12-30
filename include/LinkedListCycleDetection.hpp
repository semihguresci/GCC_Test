#ifndef LINKED_LIST_CYCLE_DETECTION_HPP
#define LINKED_LIST_CYCLE_DETECTION_HPP

#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

namespace linked_list_cycle_detection
{
template <typename T>
struct ListNode
{
  T val;
  ListNode<T>* next;
  explicit ListNode(T x)
      : val(std::move_if_noexcept(x))
      , next(nullptr)
  {}
};

namespace detail
{
template <typename Node>
Node* cycle_meeting_point(Node* head)
{
  auto* slow = head;
  auto* fast = head;

  while (fast && fast->next)
  {
    slow = slow->next;
    fast = fast->next->next;

    if (slow == fast)
    {
      return slow;
    }
  }
  return nullptr;
}
} // namespace detail

template <typename T>
bool has_cycle(const ListNode<T>* head)
{
  return detail::cycle_meeting_point(head) != nullptr;
}

template <typename T>
void delete_list(ListNode<T>* head) noexcept
{
  if (auto* meeting = detail::cycle_meeting_point(head))
  {
    // Find the cycle entry, then unlink its predecessor so all nodes stay
    // reachable from the original head and are destroyed exactly once.
    auto* entry = head;
    while (entry != meeting)
    {
      entry   = entry->next;
      meeting = meeting->next;
    }
    auto* tail = entry;
    while (tail->next != entry)
    {
      tail = tail->next;
    }
    tail->next = nullptr;
  }
  while (head)
  {
    auto* next = head->next;
    delete head;
    head = next;
  }
}

template <typename T>
using ListOwner = std::unique_ptr<ListNode<T>, decltype(&delete_list<T>)>;

template <typename T>
auto vector_to_list(const std::vector<T>& vec) -> ListNode<T>*
{
  if (vec.empty())
  {
    return nullptr;
  }

  ListOwner<T> head(new ListNode<T>(vec[0]), &delete_list<T>);
  ListNode<T>* current = head.get();

  for (std::size_t i = 1; i < vec.size(); ++i)
  {
    current->next = new ListNode<T>(vec[i]);
    current       = current->next;
  }
  return head.release();
}

template <typename T>
void create_cycle(ListNode<T>* head, int pos)
{
  if (!head)
  {
    return;
  }

  ListNode<T>* cycle_node = nullptr;
  ListNode<T>* current    = head;
  int index               = 0;

  if (!head->next)
  {
    if (pos == 0 || pos == -1)
    {
      head->next = head;
    }
    return;
  }

  while (current->next)
  {
    if (index == pos)
    {
      cycle_node = current;
    }
    current = current->next;
    index++;
  }

  if (pos == -1 || index == pos)
  {
    current->next = current;
  }
  else if (cycle_node)
  {
    current->next = cycle_node;
  }
}
} // namespace linked_list_cycle_detection
#endif // !LINKED_LIST_CYCLE_DETECTION_HPP
