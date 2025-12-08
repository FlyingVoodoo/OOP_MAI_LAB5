#include <gtest/gtest.h>
#include "queue.hpp"
#include "allocator.hpp"
#include <memory_resource>
#include <string>

TEST(AllocatorTest, BasicAllocation) {
    Allocator allocator;
    void* ptr = allocator.allocate(64, alignof(std::max_align_t));
    ASSERT_NE(ptr, nullptr);
    allocator.deallocate(ptr, 64, alignof(std::max_align_t));
}

TEST(AllocatorTest, MultipleAllocations) {
    Allocator allocator;
    void* ptr1 = allocator.allocate(32, alignof(std::max_align_t));
    void* ptr2 = allocator.allocate(64, alignof(std::max_align_t));
    void* ptr3 = allocator.allocate(128, alignof(std::max_align_t));
    
    ASSERT_NE(ptr1, nullptr);
    ASSERT_NE(ptr2, nullptr);
    ASSERT_NE(ptr3, nullptr);
    
    allocator.deallocate(ptr1, 32, alignof(std::max_align_t));
    allocator.deallocate(ptr2, 64, alignof(std::max_align_t));
    allocator.deallocate(ptr3, 128, alignof(std::max_align_t));
}

TEST(AllocatorTest, ReuseFreedMemory) {
    Allocator allocator;
    void* ptr1 = allocator.allocate(64, alignof(std::max_align_t));
    allocator.deallocate(ptr1, 64, alignof(std::max_align_t));
    
    void* ptr2 = allocator.allocate(64, alignof(std::max_align_t));
    ASSERT_NE(ptr2, nullptr);
    allocator.deallocate(ptr2, 64, alignof(std::max_align_t));
}

TEST(QueueTest, Construction) {
    Allocator allocator;
    Queue<int> queue(&allocator);
    
    EXPECT_TRUE(queue.is_empty());
    EXPECT_EQ(queue.size(), 0);
}

TEST(QueueTest, EnqueueSingleElement) {
    Allocator allocator;
    Queue<int> queue(&allocator);
    
    queue.enqueue(42);
    
    EXPECT_FALSE(queue.is_empty());
    EXPECT_EQ(queue.size(), 1);
    EXPECT_EQ(queue.front(), 42);
}

TEST(QueueTest, EnqueueMultipleElements) {
    Allocator allocator;
    Queue<int> queue(&allocator);
    
    queue.enqueue(1);
    queue.enqueue(2);
    queue.enqueue(3);
    
    EXPECT_EQ(queue.size(), 3);
    EXPECT_EQ(queue.front(), 1);
}

TEST(QueueTest, DequeueSingleElement) {
    Allocator allocator;
    Queue<int> queue(&allocator);
    
    queue.enqueue(42);
    int value = queue.dequeue();
    
    EXPECT_EQ(value, 42);
    EXPECT_TRUE(queue.is_empty());
    EXPECT_EQ(queue.size(), 0);
}

TEST(QueueTest, DequeueMultipleElements) {
    Allocator allocator;
    Queue<int> queue(&allocator);
    
    queue.enqueue(1);
    queue.enqueue(2);
    queue.enqueue(3);
    
    EXPECT_EQ(queue.dequeue(), 1);
    EXPECT_EQ(queue.dequeue(), 2);
    EXPECT_EQ(queue.dequeue(), 3);
    EXPECT_TRUE(queue.is_empty());
}

TEST(QueueTest, FIFOOrder) {
    Allocator allocator;
    Queue<int> queue(&allocator);
    
    for (int i = 1; i <= 10; ++i) {
        queue.enqueue(i);
    }
    
    for (int i = 1; i <= 10; ++i) {
        EXPECT_EQ(queue.dequeue(), i);
    }
}

TEST(QueueTest, DequeueFromEmptyThrows) {
    Allocator allocator;
    Queue<int> queue(&allocator);
    
    EXPECT_THROW(queue.dequeue(), std::out_of_range);
}

TEST(QueueTest, FrontFromEmptyThrows) {
    Allocator allocator;
    Queue<int> queue(&allocator);
    
    EXPECT_THROW(queue.front(), std::out_of_range);
}

TEST(QueueIteratorTest, EmptyQueueIteration) {
    Allocator allocator;
    Queue<int> queue(&allocator);
    
    int count = 0;
    for (auto it = queue.begin(); it != queue.end(); ++it) {
        ++count;
    }
    EXPECT_EQ(count, 0);
}

TEST(QueueIteratorTest, IterateThroughElements) {
    Allocator allocator;
    Queue<int> queue(&allocator);
    
    queue.enqueue(1);
    queue.enqueue(2);
    queue.enqueue(3);
    
    std::vector<int> values;
    for (int val : queue) {
        values.push_back(val);
    }
    
    ASSERT_EQ(values.size(), 3);
    EXPECT_EQ(values[0], 1);
    EXPECT_EQ(values[1], 2);
    EXPECT_EQ(values[2], 3);
}

TEST(QueueIteratorTest, RangeBasedForLoop) {
    Allocator allocator;
    Queue<int> queue(&allocator);
    
    for (int i = 0; i < 5; ++i) {
        queue.enqueue(i * 10);
    }
    
    int expected = 0;
    for (int value : queue) {
        EXPECT_EQ(value, expected * 10);
        ++expected;
    }
    EXPECT_EQ(expected, 5);
}

TEST(QueueIteratorTest, IteratorEquality) {
    Allocator allocator;
    Queue<int> queue(&allocator);
    
    queue.enqueue(1);
    queue.enqueue(2);
    
    auto it1 = queue.begin();
    auto it2 = queue.begin();
    
    EXPECT_TRUE(it1 == it2);
    EXPECT_FALSE(it1 != it2);
    
    ++it1;
    EXPECT_FALSE(it1 == it2);
    EXPECT_TRUE(it1 != it2);
}

TEST(QueueComplexTest, StringQueue) {
    Allocator allocator;
    Queue<std::string> queue(&allocator);
    
    queue.enqueue("hello");
    queue.enqueue("world");
    queue.enqueue("test");
    
    EXPECT_EQ(queue.dequeue(), "hello");
    EXPECT_EQ(queue.dequeue(), "world");
    EXPECT_EQ(queue.front(), "test");
}

TEST(QueueComplexTest, PairQueue) {
    Allocator allocator;
    Queue<std::pair<int, std::string>> queue(&allocator);
    
    queue.enqueue({1, "one"});
    queue.enqueue({2, "two"});
    
    auto first = queue.dequeue();
    EXPECT_EQ(first.first, 1);
    EXPECT_EQ(first.second, "one");
    
    auto second = queue.front();
    EXPECT_EQ(second.first, 2);
    EXPECT_EQ(second.second, "two");
}

TEST(QueueStressTest, LargeNumberOfElements) {
    Allocator allocator;
    Queue<int> queue(&allocator);
    
    const int N = 1000;
    
    for (int i = 0; i < N; ++i) {
        queue.enqueue(i);
    }
    
    EXPECT_EQ(queue.size(), N);
    
    for (int i = 0; i < N; ++i) {
        EXPECT_EQ(queue.dequeue(), i);
    }
    
    EXPECT_TRUE(queue.is_empty());
}

TEST(QueueStressTest, InterleavedOperations) {
    Allocator allocator;
    Queue<int> queue(&allocator);
    
    for (int i = 0; i < 100; ++i) {
        queue.enqueue(i);
        if (i % 3 == 0 && !queue.is_empty()) {
            queue.dequeue();
        }
    }
    
    EXPECT_FALSE(queue.is_empty());
    
    while (!queue.is_empty()) {
        queue.dequeue();
    }
    
    EXPECT_TRUE(queue.is_empty());
    EXPECT_EQ(queue.size(), 0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
