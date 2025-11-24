#include "CustomMemoryResource.hpp"

#include <iostream>

void* CustomMemoryResource::do_allocate(std::size_t bytes, std::size_t alignment) {
  for (auto it = free_blocks.begin(); it != free_blocks.end(); ++it) {
    if (it->bytes >= bytes && it->alignment >= alignment) {
      void* ptr = it->ptr;
      std::size_t saved_bytes = it->bytes;
      std::size_t saved_alignment = it->alignment;

      free_blocks.erase(it);
      allocated_blocks.emplace_back(ptr, saved_bytes, saved_alignment);

      return ptr;
    }
  }

  void* ptr = ::operator new(bytes, std::align_val_t(alignment));
  allocated_blocks.emplace_back(ptr, bytes, alignment);

  return ptr;
}

void CustomMemoryResource::do_deallocate(void* ptr, std::size_t bytes, std::size_t alignment) {
  for (auto it = allocated_blocks.begin(); it != allocated_blocks.end(); ++it) {
    if (it->ptr == ptr) {
      free_blocks.emplace_back(it->ptr, it->bytes, it->alignment);
      allocated_blocks.erase(it);

      return;
    }
  }
}

bool CustomMemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
  return this == &other;
}

CustomMemoryResource::~CustomMemoryResource() {
  for (const auto& block : allocated_blocks) {
    ::operator delete(block.ptr, std::align_val_t(block.alignment));
  }

  for (const auto& block : free_blocks) {
    ::operator delete(block.ptr, std::align_val_t(block.alignment));
  }

  allocated_blocks.clear();
  free_blocks.clear();
}

std::size_t CustomMemoryResource::AllocatedCount() const {
  return allocated_blocks.size();
}

std::size_t CustomMemoryResource::FreeCount() const {
  return free_blocks.size();
}