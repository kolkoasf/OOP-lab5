#pragma once

#include <cstddef>
#include <iostream>
#include <list>
#include <memory_resource>

class CustomMemoryResource : public std::pmr::memory_resource {
 private:
  struct BlockInfo {
    void* ptr;
    std::size_t bytes;
    std::size_t alignment;
    BlockInfo(void* p, std::size_t b, std::size_t a) : ptr(p), bytes(b), alignment(a) {
    }
  };

  std::list<BlockInfo> allocated_blocks;
  std::list<BlockInfo> free_blocks;

 protected:
  void* do_allocate(std::size_t bytes, std::size_t alignment) override;

  void do_deallocate(void* ptr, std::size_t bytes, std::size_t alignment) override;

  bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

 public:
  ~CustomMemoryResource();

  void* allocate(std::size_t bytes, std::size_t alignment = 8) {
    return do_allocate(bytes, alignment);
  }

  void deallocate(void* ptr, std::size_t bytes, std::size_t alignment = 8) {
    do_deallocate(ptr, bytes, alignment);
  }

  std::size_t AllocatedCount() const;

  std::size_t FreeCount() const;
};