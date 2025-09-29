#include "../include/memory_manager.h"
#include <cstdlib>
#include <cstring>
#include <iostream>

namespace MemoryManager {

void demonstrate_double_free(size_t size)
{
    std::cout << "Demonstrating double free with " << size << " bytes"
              << std::endl;

    // Allocate memory
    void* ptr = malloc(size);
    if (!ptr) {
        std::cout << "Failed to allocate memory" << std::endl;
        return;
    }

    // Initialize memory with pattern
    memset(ptr, 0xAA, size);
    std::cout << "Memory allocated and initialized at address: " << ptr
              << std::endl;

    // First free - this is legitimate
    std::cout << "Performing first free..." << std::endl;
    free(ptr);

    // Second free - this will cause undefined behavior/crash
    std::cout << "Performing second free (double free)..." << std::endl;
    free(ptr); // DOUBLE FREE BUG!

    std::cout
        << "If you see this message, the double free didn't crash immediately"
        << std::endl;
}

void demonstrate_use_after_free(size_t size)
{
    std::cout << "Demonstrating use after free with " << size << " bytes"
              << std::endl;

    // Allocate memory
    char* ptr = static_cast<char*>(malloc(size));
    if (!ptr) {
        std::cout << "Failed to allocate memory" << std::endl;
        return;
    }

    // Initialize memory
    for (size_t i = 0; i < size; ++i) {
        ptr[i] = 'Z';
    }
    std::cout << "Memory allocated and initialized" << std::endl;

    // Free the memory
    std::cout << "Freeing memory..." << std::endl;
    free(ptr);

    // Use after free - accessing freed memory
    std::cout << "Accessing freed memory (use after free)..." << std::endl;
    for (size_t i = 0; i < size; ++i) {
        ptr[i] = 'X'; // USE AFTER FREE BUG!
    }

    std::cout << "Use after free completed" << std::endl;
}

void* allocate_memory(size_t size)
{
    void* ptr = malloc(size);
    if (ptr) {
        std::cout << "Allocated " << size << " bytes at address: " << ptr
                  << std::endl;
    } else {
        std::cout << "Failed to allocate " << size << " bytes" << std::endl;
    }
    return ptr;
}

void free_memory(void* ptr)
{
    if (ptr) {
        std::cout << "Freeing memory at address: " << ptr << std::endl;
        free(ptr);
    } else {
        std::cout << "Attempted to free null pointer" << std::endl;
    }
}

} // namespace MemoryManager
