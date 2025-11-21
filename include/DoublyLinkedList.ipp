#pragma once

#include <iostream>

template <typename T>
DoublyLinkedList<T>::Node::Node(const T& value) : data(value), prev(nullptr), next(nullptr) {
}

template <typename T>
DoublyLinkedList<T>::Iterator::Iterator(Node* node, Node* tail) : current(node), list_tail(tail) {
}

template <typename T>
typename DoublyLinkedList<T>::Iterator::reference DoublyLinkedList<T>::Iterator::operator*() const {
  return current->data;
}

template <typename T>
typename DoublyLinkedList<T>::Iterator::pointer DoublyLinkedList<T>::Iterator::operator->() const {
  return &(current->data);
}

template <typename T>
typename DoublyLinkedList<T>::Iterator& DoublyLinkedList<T>::Iterator::operator++() {
  if (current != nullptr) {
    current = current->next;
  }
  return *this;
}

template <typename T>
typename DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::Iterator::operator++(int) {
  Iterator temp = *this;
  ++(*this);
  return temp;
}

template <typename T>
typename DoublyLinkedList<T>::Iterator& DoublyLinkedList<T>::Iterator::operator--() {
  if (current == nullptr && list_tail != nullptr) {
    current = list_tail;
  } else if (current != nullptr && current->prev != nullptr) {
    current = current->prev;
  }
  return *this;
}

template <typename T>
typename DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::Iterator::operator--(int) {
  Iterator temp = *this;
  --(*this);
  return temp;
}

template <typename T>
bool DoublyLinkedList<T>::Iterator::operator==(const Iterator& other) const {
  return current == other.current;
}

template <typename T>
bool DoublyLinkedList<T>::Iterator::operator!=(const Iterator& other) const {
  return current != other.current;
}

template <typename T>
DoublyLinkedList<T>::DoublyLinkedList(std::pmr::memory_resource* mr)
    : head(nullptr), tail(nullptr), sz(0), allocator(mr) {
}

template <typename T>
DoublyLinkedList<T>::~DoublyLinkedList() {
  Clear();
}

template <typename T>
void DoublyLinkedList<T>::PushFront(const T& value) {
  Node* new_node = allocator.allocate(1);
  allocator.construct(new_node, value);

  new_node->next = head;
  new_node->prev = nullptr;

  if (head != nullptr) {
    head->prev = new_node;
  } else {
    tail = new_node;
  }

  head = new_node;
  ++sz;
}

template <typename T>
void DoublyLinkedList<T>::PushBack(const T& value) {
  Node* new_node = allocator.allocate(1);
  allocator.construct(new_node, value);

  new_node->next = nullptr;
  new_node->prev = tail;

  if (tail != nullptr) {
    tail->next = new_node;
  } else {
    head = new_node;
  }

  tail = new_node;
  ++sz;
}

template <typename T>
void DoublyLinkedList<T>::PopFront() {
  if (head == nullptr)
    return;

  Node* temp = head;
  head = head->next;

  if (head != nullptr) {
    head->prev = nullptr;
  } else {
    tail = nullptr;
  }

  allocator.destroy(temp);
  allocator.deallocate(temp, 1);
  --sz;
}

template <typename T>
void DoublyLinkedList<T>::PopBack() {
  if (tail == nullptr)
    return;

  Node* temp = tail;
  tail = tail->prev;

  if (tail != nullptr) {
    tail->next = nullptr;
  } else {
    head = nullptr;
  }

  allocator.destroy(temp);
  allocator.deallocate(temp, 1);
  --sz;
}

template <typename T>
typename DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::Insert(Iterator pos, const T& value) {
  Node* node = allocator.allocate(1);
  allocator.construct(node, value);

  Node* pos_node = pos.current;

  if (pos_node == nullptr) {
    PushBack(value);
    allocator.destroy(node);
    allocator.deallocate(node, 1);
    return Iterator(tail, tail);
  }

  Node* prev_node = pos_node->prev;

  node->next = pos_node;
  node->prev = prev_node;

  pos_node->prev = node;

  if (prev_node != nullptr) {
    prev_node->next = node;
  } else {
    head = node;
  }

  ++sz;
  return Iterator(node, tail);
}

template <typename T>
typename DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::Erase(Iterator pos) {
  if (pos.current == nullptr)
    return Iterator(nullptr, tail);

  Node* node = pos.current;
  Node* next_node = node->next;
  Node* prev_node = node->prev;

  if (prev_node != nullptr) {
    prev_node->next = next_node;
  } else {
    head = next_node;
  }

  if (next_node != nullptr) {
    next_node->prev = prev_node;
  } else {
    tail = prev_node;
  }

  allocator.destroy(node);
  allocator.deallocate(node, 1);
  --sz;

  return Iterator(next_node, tail);
}

template <typename T>
void DoublyLinkedList<T>::Clear() {
  while (head != nullptr) {
    PopFront();
  }
}

template <typename T>
std::size_t DoublyLinkedList<T>::Size() const {
  return sz;
}

template <typename T>
bool DoublyLinkedList<T>::Empty() const {
  return sz == 0;
}

template <typename T>
typename DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::begin() {
  return Iterator(head, tail);
}

template <typename T>
typename DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::end() {
  return Iterator(nullptr, tail);
}
