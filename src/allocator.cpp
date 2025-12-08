#include "allocator.hpp"

void* Allocator::do_allocate(size_t bytes, size_t alignment) {
    if (!free_blocks_.empty()) {
        void* ptr = free_blocks_.back();
        free_blocks_.pop_back();
        return ptr;
    }
    void* ptr = upstream_resource_->allocate(bytes, alignment);
    allocated_blocks_.emplace_back(ptr, bytes);
    return ptr;
}

void Allocator::do_deallocate(void* p, size_t bytes, size_t alignment) {
    free_blocks_.push_back(p);
}

bool Allocator::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}

Allocator::~Allocator() noexcept {
    for (const auto& block : allocated_blocks_) {
        upstream_resource_->deallocate(block.first, block.second, alignof(std::max_align_t));
    }

    allocated_blocks_.clear();
}

