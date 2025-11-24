#include <gtest/gtest.h>

#include "CustomMemoryResource.hpp"
#include "DoublyLinkedList.hpp"

#include <sstream>
#include <string>

struct Person {
  std::string name;
  int age;
  double height;

  Person(const std::string& n = "", int a = 0, double h = 0.0) : name(n), age(a), height(h) {
  }

  bool operator==(const Person& other) const {
    return name == other.name && age == other.age && height == other.height;
  }

  friend std::ostream& operator<<(std::ostream& os, const Person& p) {
    os << "{" << p.name << ", " << p.age << ", " << p.height << "m}";
    return os;
  }
};

class CustomMemoryResourceTest : public ::testing::Test {
 protected:
  CustomMemoryResource mr;
};

class DoublyLinkedListTest : public ::testing::Test {
 protected:
  CustomMemoryResource mr;
};

TEST_F(CustomMemoryResourceTest, InitialState) {
  EXPECT_EQ(mr.AllocatedCount(), 0);
  EXPECT_EQ(mr.FreeCount(), 0);
}

TEST_F(CustomMemoryResourceTest, AllocateNewBlock) {
  void* ptr1 = mr.allocate(100, 8);
  EXPECT_NE(ptr1, nullptr);
  EXPECT_EQ(mr.AllocatedCount(), 1);
  EXPECT_EQ(mr.FreeCount(), 0);

  void* ptr2 = mr.allocate(100, 8);
  EXPECT_NE(ptr2, nullptr);
  EXPECT_NE(ptr1, ptr2);
  EXPECT_EQ(mr.AllocatedCount(), 2);
}

TEST_F(CustomMemoryResourceTest, DeallocateAndReuse) {
  void* ptr1 = mr.allocate(100, 8);
  EXPECT_EQ(mr.AllocatedCount(), 1);

  mr.deallocate(ptr1, 100, 8);
  EXPECT_EQ(mr.AllocatedCount(), 0);
  EXPECT_EQ(mr.FreeCount(), 1);

  void* ptr2 = mr.allocate(100, 8);
  EXPECT_EQ(ptr1, ptr2);
  EXPECT_EQ(mr.AllocatedCount(), 1);
  EXPECT_EQ(mr.FreeCount(), 0);
}

TEST_F(CustomMemoryResourceTest, DeallocateSmallerBlock) {
  void* ptr1 = mr.allocate(100, 8);
  mr.deallocate(ptr1, 100, 8);
  EXPECT_EQ(mr.FreeCount(), 1);

  void* ptr2 = mr.allocate(50, 8);
  EXPECT_EQ(ptr1, ptr2);
  EXPECT_EQ(mr.FreeCount(), 0);
}

TEST_F(CustomMemoryResourceTest, DoesNotReuseIncompatibleBlock) {
  void* ptr1 = mr.allocate(50, 8);
  mr.deallocate(ptr1, 50, 8);

  void* ptr2 = mr.allocate(100, 8);
  EXPECT_NE(ptr1, ptr2);
  EXPECT_EQ(mr.AllocatedCount(), 1);
  EXPECT_EQ(mr.FreeCount(), 1);
}

TEST_F(CustomMemoryResourceTest, MultipleAllocationsAndDeallocations) {
  std::vector<void*> ptrs;
  for (int i = 0; i < 5; ++i) {
    ptrs.push_back(mr.allocate(64, 8));
  }
  EXPECT_EQ(mr.AllocatedCount(), 5);

  for (int i = 0; i < 3; ++i) {
    mr.deallocate(ptrs[i], 64, 8);
  }
  EXPECT_EQ(mr.AllocatedCount(), 2);
  EXPECT_EQ(mr.FreeCount(), 3);
}

TEST_F(DoublyLinkedListTest, EmptyListInitialization) {
  DoublyLinkedList<int> list(&mr);
  EXPECT_TRUE(list.Empty());
  EXPECT_EQ(list.Size(), 0);
}

TEST_F(DoublyLinkedListTest, PushBackSingleElement) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(42);

  EXPECT_FALSE(list.Empty());
  EXPECT_EQ(list.Size(), 1);

  auto it = list.begin();
  EXPECT_EQ(*it, 42);
  EXPECT_EQ(++it, list.end());
}

TEST_F(DoublyLinkedListTest, PushBackMultipleElements) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(10);
  list.PushBack(20);
  list.PushBack(30);

  EXPECT_EQ(list.Size(), 3);

  int values[3] = {10, 20, 30};
  int i = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, values[i++]);
  }
}

TEST_F(DoublyLinkedListTest, PushFrontSingleElement) {
  DoublyLinkedList<int> list(&mr);
  list.PushFront(42);

  EXPECT_EQ(list.Size(), 1);
  EXPECT_EQ(*list.begin(), 42);
}

TEST_F(DoublyLinkedListTest, PushFrontAndBack) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(20);
  list.PushFront(10);
  list.PushBack(30);

  EXPECT_EQ(list.Size(), 3);

  int values[3] = {10, 20, 30};
  int i = 0;
  for (const auto& val : list) {
    EXPECT_EQ(val, values[i++]);
  }
}

TEST_F(DoublyLinkedListTest, PopFrontSingleElement) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(42);
  list.PopFront();

  EXPECT_TRUE(list.Empty());
  EXPECT_EQ(list.Size(), 0);
}

TEST_F(DoublyLinkedListTest, PopBackSingleElement) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(42);
  list.PopBack();

  EXPECT_TRUE(list.Empty());
  EXPECT_EQ(list.Size(), 0);
}

TEST_F(DoublyLinkedListTest, PopFrontMultipleElements) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(10);
  list.PushBack(20);
  list.PushBack(30);

  list.PopFront();
  EXPECT_EQ(list.Size(), 2);
  EXPECT_EQ(*list.begin(), 20);

  list.PopFront();
  EXPECT_EQ(list.Size(), 1);
  EXPECT_EQ(*list.begin(), 30);
}

TEST_F(DoublyLinkedListTest, PopBackMultipleElements) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(10);
  list.PushBack(20);
  list.PushBack(30);

  list.PopBack();
  EXPECT_EQ(list.Size(), 2);

  auto it = list.begin();
  ++it;
  EXPECT_EQ(*it, 20);
}

TEST_F(DoublyLinkedListTest, ClearEmptyList) {
  DoublyLinkedList<int> list(&mr);
  list.Clear();
  EXPECT_TRUE(list.Empty());
}

TEST_F(DoublyLinkedListTest, ClearNonEmptyList) {
  DoublyLinkedList<int> list(&mr);
  for (int i = 0; i < 5; ++i) {
    list.PushBack(i);
  }

  EXPECT_EQ(list.Size(), 5);
  list.Clear();
  EXPECT_EQ(list.Size(), 0);
  EXPECT_TRUE(list.Empty());
}

TEST_F(DoublyLinkedListTest, IteratorEquality) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(10);

  auto it1 = list.begin();
  auto it2 = list.begin();
  EXPECT_EQ(it1, it2);

  ++it1;
  EXPECT_NE(it1, it2);
  EXPECT_EQ(it1, list.end());
}

TEST_F(DoublyLinkedListTest, IteratorIncrement) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(10);
  list.PushBack(20);
  list.PushBack(30);

  auto it = list.begin();
  EXPECT_EQ(*it, 10);

  auto it_copy = it++;
  EXPECT_EQ(*it_copy, 10);
  EXPECT_EQ(*it, 20);

  ++it;
  EXPECT_EQ(*it, 30);
}

TEST_F(DoublyLinkedListTest, BidirectionalIteratorDecrement) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(10);
  list.PushBack(20);
  list.PushBack(30);

  auto it = list.end();
  --it;
  EXPECT_EQ(*it, 30);

  --it;
  EXPECT_EQ(*it, 20);

  auto it_copy = it--;
  EXPECT_EQ(*it_copy, 20);
  EXPECT_EQ(*it, 10);
}

TEST_F(DoublyLinkedListTest, BidirectionalIteratorPostDecrement) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(100);
  list.PushBack(200);
  list.PushBack(300);

  auto it = list.end();
  auto it_copy = it--;
  EXPECT_EQ(it_copy, list.end());
  EXPECT_EQ(*it, 300);
}

TEST_F(DoublyLinkedListTest, InsertAtBegin) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(10);
  list.PushBack(30);

  auto it = list.begin();
  list.Insert(it, 5);

  EXPECT_EQ(list.Size(), 3);

  int values[3] = {5, 10, 30};
  int i = 0;
  for (const auto& val : list) {
    EXPECT_EQ(val, values[i++]);
  }
}

TEST_F(DoublyLinkedListTest, InsertInMiddle) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(10);
  list.PushBack(20);
  list.PushBack(40);

  auto it = list.begin();
  ++it;
  ++it;
  auto inserted = list.Insert(it, 30);

  EXPECT_EQ(list.Size(), 4);
  EXPECT_EQ(*inserted, 30);

  int values[4] = {10, 20, 30, 40};
  int i = 0;
  for (const auto& val : list) {
    EXPECT_EQ(val, values[i++]);
  }
}

TEST_F(DoublyLinkedListTest, InsertAtEnd) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(10);
  list.PushBack(20);

  list.Insert(list.end(), 30);

  EXPECT_EQ(list.Size(), 3);

  int values[3] = {10, 20, 30};
  int i = 0;
  for (const auto& val : list) {
    EXPECT_EQ(val, values[i++]);
  }
}

TEST_F(DoublyLinkedListTest, EraseFirst) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(10);
  list.PushBack(20);
  list.PushBack(30);

  auto it = list.Erase(list.begin());

  EXPECT_EQ(list.Size(), 2);
  EXPECT_EQ(*it, 20);

  int values[2] = {20, 30};
  int i = 0;
  for (const auto& val : list) {
    EXPECT_EQ(val, values[i++]);
  }
}

TEST_F(DoublyLinkedListTest, EraseMiddle) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(10);
  list.PushBack(20);
  list.PushBack(30);

  auto it = list.begin();
  ++it;
  auto next_it = list.Erase(it);

  EXPECT_EQ(list.Size(), 2);
  EXPECT_EQ(*next_it, 30);

  int values[2] = {10, 30};
  int i = 0;
  for (const auto& val : list) {
    EXPECT_EQ(val, values[i++]);
  }
}

TEST_F(DoublyLinkedListTest, EraseLast) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(10);
  list.PushBack(20);
  list.PushBack(30);

  auto it = list.begin();
  ++it;
  ++it;
  auto end_it = list.Erase(it);

  EXPECT_EQ(list.Size(), 2);
  EXPECT_EQ(end_it, list.end());

  int values[2] = {10, 20};
  int i = 0;
  for (const auto& val : list) {
    EXPECT_EQ(val, values[i++]);
  }
}

TEST_F(DoublyLinkedListTest, EraseAll) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(10);
  list.PushBack(20);
  list.PushBack(30);

  auto it = list.begin();
  while (it != list.end()) {
    it = list.Erase(it);
  }

  EXPECT_EQ(list.Size(), 0);
  EXPECT_TRUE(list.Empty());
}

TEST_F(DoublyLinkedListTest, RangeBasedFor) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(1);
  list.PushBack(2);
  list.PushBack(3);

  int sum = 0;
  for (int val : list) {
    sum += val;
  }
  EXPECT_EQ(sum, 6);
}

TEST_F(DoublyLinkedListTest, ConstRangeBasedFor) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(5);
  list.PushBack(10);

  int sum = 0;
  for (const auto& val : list) {
    sum += val;
  }
  EXPECT_EQ(sum, 15);
}

TEST_F(DoublyLinkedListTest, PopFrontEmptyListDoesNotCrash) {
  DoublyLinkedList<int> list(&mr);
  EXPECT_NO_THROW(list.PopFront());
  EXPECT_TRUE(list.Empty());
}

TEST_F(DoublyLinkedListTest, PopBackEmptyListDoesNotCrash) {
  DoublyLinkedList<int> list(&mr);
  EXPECT_NO_THROW(list.PopBack());
  EXPECT_TRUE(list.Empty());
}

TEST_F(DoublyLinkedListTest, AlternatingPushAndPop) {
  DoublyLinkedList<int> list(&mr);

  list.PushBack(1);
  list.PushFront(0);
  list.PushBack(2);
  EXPECT_EQ(list.Size(), 3);

  list.PopFront();
  list.PopBack();
  EXPECT_EQ(list.Size(), 1);
  EXPECT_EQ(*list.begin(), 1);
}

TEST_F(DoublyLinkedListTest, ComplexTypeStorage) {
  struct Data {
    int value;
    double ratio;

    Data(int v = 0, double r = 0.0) : value(v), ratio(r) {
    }

    bool operator==(const Data& other) const {
      return value == other.value && ratio == other.ratio;
    }
  };

  DoublyLinkedList<Data> list(&mr);
  list.PushBack(Data(10, 1.5));
  list.PushBack(Data(20, 2.5));

  EXPECT_EQ(list.Size(), 2);

  auto it = list.begin();
  EXPECT_EQ(*it, Data(10, 1.5));
  ++it;
  EXPECT_EQ(*it, Data(20, 2.5));
}

TEST_F(DoublyLinkedListTest, LargeNumberOfElements) {
  DoublyLinkedList<int> list(&mr);

  for (int i = 0; i < 100; ++i) {
    list.PushBack(i);
  }

  EXPECT_EQ(list.Size(), 100);

  int count = 0;
  for (int val : list) {
    EXPECT_EQ(val, count++);
  }
  EXPECT_EQ(count, 100);
}

TEST_F(DoublyLinkedListTest, PopAllElements) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(1);
  list.PushBack(2);
  list.PushBack(3);

  while (!list.Empty()) {
    list.PopFront();
  }

  EXPECT_EQ(list.Size(), 0);
  EXPECT_TRUE(list.Empty());
}

class IntegrationTest : public ::testing::Test {
 protected:
  CustomMemoryResource mr;
};

TEST_F(IntegrationTest, SimpleTypesIntegration) {
  DoublyLinkedList<int> list(&mr);

  list.PushBack(10);
  list.PushBack(20);
  list.PushBack(30);
  list.PushFront(5);
  list.PushFront(1);

  EXPECT_EQ(list.Size(), 5);

  std::vector<int> expected = {1, 5, 10, 20, 30};
  int idx = 0;
  for (const auto& val : list) {
    EXPECT_EQ(val, expected[idx++]);
  }

  list.PopFront();
  list.PopBack();

  EXPECT_EQ(list.Size(), 3);
  EXPECT_EQ(*list.begin(), 5);

  EXPECT_EQ(mr.AllocatedCount(), 3);
}

TEST_F(IntegrationTest, ComplexTypesIntegration) {
  DoublyLinkedList<Person> people(&mr);

  people.PushBack(Person("Alice", 25, 1.65));
  people.PushBack(Person("Bob", 30, 1.80));
  people.PushBack(Person("Charlie", 28, 1.75));
  people.PushFront(Person("Diana", 22, 1.70));

  EXPECT_EQ(people.Size(), 4);

  std::vector<Person> expected = {Person("Diana", 22, 1.70), Person("Alice", 25, 1.65),
                                  Person("Bob", 30, 1.80), Person("Charlie", 28, 1.75)};

  int idx = 0;
  for (const auto& person : people) {
    EXPECT_EQ(person, expected[idx++]);
  }

  people.PopFront();
  people.PopBack();

  EXPECT_EQ(people.Size(), 2);

  EXPECT_EQ(mr.AllocatedCount(), 2);
}

TEST_F(IntegrationTest, MemoryReuseIntegration) {
  DoublyLinkedList<int> list(&mr);

  EXPECT_EQ(mr.AllocatedCount(), 0);

  list.PushBack(100);
  list.PushBack(200);
  list.PushBack(300);

  EXPECT_EQ(list.Size(), 3);
  EXPECT_EQ(mr.AllocatedCount(), 3);

  list.Clear();

  EXPECT_EQ(list.Size(), 0);
  EXPECT_EQ(mr.AllocatedCount(), 0);
  EXPECT_EQ(mr.FreeCount(), 3);

  list.PushBack(400);
  list.PushBack(500);
  list.PushBack(600);

  EXPECT_EQ(list.Size(), 3);
  EXPECT_EQ(mr.AllocatedCount(), 3);
  EXPECT_EQ(mr.FreeCount(), 0);

  std::vector<int> values = {400, 500, 600};
  int idx = 0;
  for (const auto& val : list) {
    EXPECT_EQ(val, values[idx++]);
  }
}

TEST_F(IntegrationTest, MixedOperationsIntegration) {
  DoublyLinkedList<int> list(&mr);

  for (int i = 1; i <= 10; ++i) {
    if (i % 2 == 0) {
      list.PushBack(i * 10);
    } else {
      list.PushFront(i * 10);
    }
  }

  EXPECT_EQ(list.Size(), 10);

  int count = 0;
  for (const auto& val : list) {
    count++;
  }
  EXPECT_EQ(count, 10);

  for (int i = 0; i < 5; ++i) {
    list.PopBack();
  }

  EXPECT_EQ(list.Size(), 5);

  EXPECT_EQ(mr.AllocatedCount(), 5);
  EXPECT_EQ(mr.FreeCount(), 5);
}

TEST_F(IntegrationTest, IteratorConsistency) {
  DoublyLinkedList<int> list(&mr);

  for (int i = 0; i < 10; ++i) {
    list.PushBack(i);
  }

  auto it1 = list.begin();
  auto it2 = list.begin();

  EXPECT_EQ(it1, it2);

  ++it1;
  ++it1;

  EXPECT_NE(it1, it2);
  EXPECT_EQ(*it2, 0);
  EXPECT_EQ(*it1, 2);

  while (it2 != list.end()) {
    ++it2;
  }

  EXPECT_EQ(it2, list.end());
}

class BidirectionalIteratorTest : public ::testing::Test {
 protected:
  CustomMemoryResource mr;
};

TEST_F(BidirectionalIteratorTest, BackwardIteration) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(10);
  list.PushBack(20);
  list.PushBack(30);
  list.PushBack(40);

  auto it = list.end();
  --it;

  std::vector<int> backward_values;
  while (it != list.begin()) {
    backward_values.push_back(*it);
    --it;
  }
  backward_values.push_back(*it);

  std::vector<int> expected = {40, 30, 20, 10};
  EXPECT_EQ(backward_values, expected);
}

TEST_F(BidirectionalIteratorTest, BidirectionalTraversal) {
  DoublyLinkedList<int> list(&mr);
  for (int i = 0; i < 5; ++i) {
    list.PushBack(i);
  }

  auto forward_it = list.begin();
  auto backward_it = list.end();
  --backward_it;

  for (int i = 0; i < 5; ++i) {
    EXPECT_EQ(*forward_it, i);
    EXPECT_EQ(*backward_it, 4 - i);

    if (i < 4) {
      ++forward_it;
      --backward_it;
    }
  }
}

class InsertEraseTest : public ::testing::Test {
 protected:
  CustomMemoryResource mr;
};

TEST_F(InsertEraseTest, ComplexInsertSequence) {
  DoublyLinkedList<int> list(&mr);
  list.PushBack(10);
  list.PushBack(40);

  auto it = list.begin();
  ++it;
  list.Insert(it, 30);

  it = list.begin();
  ++it;
  list.Insert(it, 20);

  std::vector<int> expected = {10, 20, 30, 40};
  int idx = 0;
  for (const auto& val : list) {
    EXPECT_EQ(val, expected[idx++]);
  }
}

TEST_F(InsertEraseTest, EraseAndReinsert) {
  DoublyLinkedList<int> list(&mr);
  for (int i = 1; i <= 5; ++i) {
    list.PushBack(i);
  }

  auto it = list.begin();
  ++it;
  auto erased = *it;
  it = list.Erase(it);

  EXPECT_EQ(list.Size(), 4);

  list.Insert(it, erased);

  std::vector<int> expected = {1, 2, 3, 4, 5};
  int idx = 0;
  for (const auto& val : list) {
    EXPECT_EQ(val, expected[idx++]);
  }
}

TEST_F(InsertEraseTest, EraseEveryOther) {
  DoublyLinkedList<int> list(&mr);
  for (int i = 1; i <= 10; ++i) {
    list.PushBack(i);
  }

  auto it = list.begin();
  ++it;
  while (it != list.end()) {
    it = list.Erase(it);
    if (it != list.end()) {
      ++it;
    }
  }

  std::vector<int> expected = {1, 3, 5, 7, 9};
  int idx = 0;
  for (const auto& val : list) {
    EXPECT_EQ(val, expected[idx++]);
  }
}