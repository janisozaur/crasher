#ifndef BUFFER_UTILS_H
#define BUFFER_UTILS_H

#include <cstddef>

namespace BufferUtils {
/**
 * Demonstrates buffer overflow by writing beyond allocated memory
 * @param size Size of buffer to allocate
 * @param overflow_amount How many bytes to overflow
 */
void demonstrate_buffer_overflow(size_t size, size_t overflow_amount);

/**
 * Demonstrates buffer underflow by reading/writing before allocated memory
 * @param size Size of buffer to allocate
 * @param underflow_amount How many bytes to underflow
 */
void demonstrate_buffer_underflow(size_t size, size_t underflow_amount);

/**
 * Utility function to create a buffer for testing
 * @param size Size of buffer to create
 * @return Pointer to allocated buffer
 */
char* create_test_buffer(size_t size);
} // namespace BufferUtils

#endif // BUFFER_UTILS_H
