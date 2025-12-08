#include "allocator.hpp"

void* Allocator::do_allocate(size_t bytes, size_t alignment) {
    if (bytes == 0) {
        return nullptr;
    }

    for (auto it = free_blocks_.begin(); it != free_blocks_.end(); ++it) {
        if (it->second >= bytes) {
            void* ptr = it->first;
            free_blocks_.erase(it);
            return ptr;
        }
    }

    void* ptr = upstream_resource_->allocate(bytes, alignment);
    allocated_blocks_.emplace_back(ptr, bytes);
    return ptr;
}

void Allocator::do_deallocate(void* p, size_t bytes, size_t alignment) {
    if (p == nullptr) {
        return;
    }
    
    free_blocks_.emplace_back(p, bytes);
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

