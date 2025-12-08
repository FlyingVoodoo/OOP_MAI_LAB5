template <typename T, typename Allocator>
Queue<T, Allocator>::~Queue() {
    using NodeTraits = std::allocator_traits<NodeAllocator>;
    while (head_ != nullptr) {
        Node* temp = head_;
        head_ = head_->next;
        NodeTraits::destroy(allocator_, temp);
        NodeTraits::deallocate(allocator_, temp, 1);
    }
}

template <typename T, typename Allocator>
void Queue<T, Allocator>::enqueue(const T& value) {
    using NodeTraits = std::allocator_traits<NodeAllocator>;
    Node* new_node = NodeTraits::allocate(allocator_, 1);

    try {
        NodeTraits::construct(allocator_, new_node, value, nullptr);
    } catch (...) {
        NodeTraits::deallocate(allocator_, new_node, 1);
        throw;
    }
    if (is_empty()) {
        head_ = tail_ = new_node;
    } else {
        tail_->next = new_node;
        tail_ = new_node;
    }
    size_++;
}

template <typename T, typename Allocator>
T Queue<T, Allocator>::dequeue() {
    using NodeTraits = std::allocator_traits<NodeAllocator>;
    if (is_empty()) {
        throw std::out_of_range("Queue is empty");
    }
    Node* temp = head_;
    T value = std::move(temp->data);
    head_ = head_->next;

    if (head_ == nullptr) {
        tail_ = nullptr;
    }
    NodeTraits::destroy(allocator_, temp);
    NodeTraits::deallocate(allocator_, temp, 1);

    size_--;
    return value;
}

template <typename T, typename Allocator>
T& Queue<T, Allocator>::front() {
    if (is_empty()) {
        throw std::out_of_range("Queue is empty");
    }
    return head_->data;
}

template <typename T, typename Allocator>
bool Queue<T, Allocator>::is_empty() const noexcept {
    return head_ == nullptr;
}

template <typename T, typename Allocator>
size_t Queue<T, Allocator>::size() const noexcept {
    return size_;
}