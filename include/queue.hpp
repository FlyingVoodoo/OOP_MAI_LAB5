#pragma once

#include <allocator.hpp>
#include <memory_resource>
#include <memory>
#include <utility>
#include <iterator>
#include <stdexcept>

template <typename T, typename Allocator = std::pmr::polymorphic_allocator<T>>
class Queue {
private:
    struct Node {
        T data;
        Node* next;

        Node(const T& value, Node* next_node) : data(value), next(next_node) {}
    };
    using traits = std::allocator_traits<Allocator>;
    using NodeAllocator = typename traits::template rebind_alloc<Node>;

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    size_t size_ = 0;
    NodeAllocator allocator_;

public:
    class Iterator {
    private:
        Node* current_;
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        explicit Iterator(Node* node = nullptr) : current_(node) {}

        reference operator*() const {
            return current_->data;
        }
        pointer operator->() const {
            return &(current_->data);
        }
        Iterator& operator++() {
            if (current_) current_ = current_->next;
            return *this;
        }
        Iterator operator++(int) {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }
        bool operator==(const Iterator& other) const {
            return current_ == other.current_;
        }
        bool operator!=(const Iterator& other) const {
            return current_ != other.current_;
        }
    };

    explicit Queue(std::pmr::memory_resource* mr) : allocator_(mr) {}

    ~Queue();
    void enqueue(const T& value);
    T dequeue();
    T& front();
    bool is_empty() const noexcept;
    size_t size() const noexcept;

    Iterator begin() {
        return Iterator(head_);
    }

    Iterator end() {
        return Iterator(nullptr);
    }
};

#include "queue.ipp"