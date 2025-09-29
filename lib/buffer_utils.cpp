#include "../include/buffer_utils.h"
#include <cstdlib>
#include <cstring>
#include <iostream>

namespace BufferUtils {

void demonstrate_buffer_overflow(size_t size, size_t overflow_amount)
{
    std::cout << "Creating buffer of size " << size << " and overflowing by "
              << overflow_amount << " bytes" << std::endl;

    // Allocate buffer on heap
    char* buffer = new char[size];

    // Initialize buffer with pattern
    for (size_t i = 0; i < size; ++i) {
        buffer[i] = 'A' + (i % 26);
    }

    std::cout << "Buffer initialized. Starting overflow..." << std::endl;

    // Deliberately overflow the buffer
    for (size_t i = 0; i < overflow_amount; ++i) {
        buffer[size + i] = 'X'; // Writing beyond allocated memory!
    }

    std::cout << "Overflow completed. Buffer contents may be corrupted."
              << std::endl;

    // Don't delete[] buffer to potentially cause more issues or let OS clean up
    delete[] buffer;
}

void demonstrate_buffer_underflow(size_t size, size_t underflow_amount)
{
    std::cout << "Creating buffer of size " << size << " and underflowing by "
              << underflow_amount << " bytes" << std::endl;

    // Allocate buffer on heap
    char* buffer = new char[size];

    // Initialize buffer
    for (size_t i = 0; i < size; ++i) {
        buffer[i] = 'B' + (i % 26);
    }

    std::cout << "Buffer initialized. Starting underflow..." << std::endl;

    // Deliberately access memory before the buffer
    for (size_t i = 1; i <= underflow_amount; ++i) {
        buffer[-i] = 'Y'; // Writing before allocated memory!
    }

    std::cout << "Underflow completed. Memory before buffer corrupted."
              << std::endl;

    delete[] buffer;
}

char* create_test_buffer(size_t size)
{
    char* buffer = new char[size];

    // Fill with recognizable pattern
    for (size_t i = 0; i < size; ++i) {
        buffer[i] = 'a' + (i % 26);
    }

    return buffer;
}

} // namespace BufferUtils
