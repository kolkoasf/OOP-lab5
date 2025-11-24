#pragma once

#include <iterator>
#include <memory_resource>

template <typename T>
class DoublyLinkedList {
 private:
  struct Node {
    T data;
    Node* prev;
    Node* next;

    Node(const T& value);
  };

  Node* head;
  Node* tail;
  std::size_t sz;
  std::pmr::polymorphic_allocator<Node> allocator;

 public:
  class Iterator {
   private:
    Node* current;
    Node* list_tail;
    friend class DoublyLinkedList;

   public:
    using iterator_category = std::bidirectional_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using value_type = T;
    using pointer = T*;
    using reference = T&;

    explicit Iterator(Node* node, Node* tail = nullptr);

    reference operator*() const;

    pointer operator->() const;

    Iterator& operator++();

    Iterator operator++(int);

    Iterator& operator--();

    Iterator operator--(int);

    bool operator==(const Iterator& other) const;

    bool operator!=(const Iterator& other) const;
  };

  explicit DoublyLinkedList(std::pmr::memory_resource* mr);

  ~DoublyLinkedList();

  DoublyLinkedList(const DoublyLinkedList&) = delete;

  DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

  void PushFront(const T& value);

  void PushBack(const T& value);

  void PopFront();

  void PopBack();

  Iterator Insert(Iterator pos, const T& value);

  Iterator Erase(Iterator pos);

  void Clear();

  std::size_t Size() const;

  bool Empty() const;

  Iterator begin();

  Iterator end();
};

#include "DoublyLinkedList.ipp"
