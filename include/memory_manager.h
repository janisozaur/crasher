#ifndef MEMORY_MANAGER_H
#define MEMORY_MANAGER_H

#include <cstddef>

namespace MemoryManager {
/**
 * Demonstrates double free vulnerability
 * @param size Size of memory to allocate
 */
void demonstrate_double_free(size_t size);

/**
 * Demonstrates use after free vulnerability
 * @param size Size of memory to allocate
 */
void demonstrate_use_after_free(size_t size);

/**
 * Allocates memory and returns pointer for manual management
 * @param size Size of memory to allocate
 * @return Pointer to allocated memory
 */
void* allocate_memory(size_t size);

/**
 * Frees allocated memory
 * @param ptr Pointer to memory to free
 */
void free_memory(void* ptr);
} // namespace MemoryManager

#endif // MEMORY_MANAGER_H
