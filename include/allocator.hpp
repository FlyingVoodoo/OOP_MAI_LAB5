#pragma once

#include <cstddef>
#include <memory_resource>
#include <vector>

class Allocator : public std::pmr::memory_resource {
public:
    Allocator() = default;
    ~Allocator() noexcept override;
    Allocator(const Allocator&) = delete;
    Allocator& operator=(const Allocator&) = delete;
    Allocator(Allocator&&) = delete;
    Allocator& operator=(Allocator&&) = delete;

protected:
    void* do_allocate(size_t, size_t) override;
    void do_deallocate(void*, size_t, size_t) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

private:
    std::vector<std::pair<void*, size_t>> allocated_blocks_;

    std::vector<void*> free_blocks_;

    size_t block_size_;
    std::pmr::memory_resource* upstream_resource_ = std::pmr::new_delete_resource();

};


