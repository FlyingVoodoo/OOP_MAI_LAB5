#include "queue.hpp"
#include "allocator.hpp"

#include <iostream>
#include <memory_resource>

int main() {
    Allocator pool_allocator;

    std::pmr::polymorphic_allocator<int> alloc(&pool_allocator);

    int n;
    std::cin >> n;

    Queue<int> arr(&pool_allocator);

    for (int i = 0; i < n; ++i) {
        int value;
        std::cin >> value;
        arr.enqueue(value);
    }

    for (int i : arr) {
        std::cout << i << " ";
    }

    if (!arr.is_empty()) {
        int val1 = arr.dequeue();
        arr.enqueue(val1);
    }

    std::cout << std::endl;

    while (!arr.is_empty()) {
        arr.dequeue();
    }
    
    for (int i : arr) { 
        std::cout << i << " ";
    }
    
    std::cout << std::endl;
    
    return 0;
}

