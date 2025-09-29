#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

#include "../include/buffer_utils.h"
#include "../include/memory_manager.h"

void show_usage(const char* program_name)
{
    std::cout << "Usage: " << program_name << " [options]" << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  --buffer-overflow <size> <overflow>   Trigger buffer overflow"
              << std::endl;
    std::cout
        << "                                        size: buffer size in bytes"
        << std::endl;
    std::cout
        << "                                        overflow: bytes to overflow"
        << std::endl;
    std::cout
        << "  --buffer-underflow <size> <underflow> Trigger buffer underflow"
        << std::endl;
    std::cout
        << "                                        size: buffer size in bytes"
        << std::endl;
    std::cout
        << "                                        underflow: bytes to underflow"
        << std::endl;
    std::cout << "  --double-free <size>                  Trigger double free"
              << std::endl;
    std::cout
        << "                                        size: memory size in bytes"
        << std::endl;
    std::cout << "  --use-after-free <size>               Trigger use after free"
              << std::endl;
    std::cout
        << "                                        size: memory size in bytes"
        << std::endl;
    std::cout << "  --help                                Show this help message"
              << std::endl;
    std::cout << std::endl;
    std::cout << "Examples:" << std::endl;
    std::cout << "  " << program_name << " --buffer-overflow 100 20" << std::endl;
    std::cout << "  " << program_name << " --buffer-underflow 50 10" << std::endl;
    std::cout << "  " << program_name << " --double-free 256" << std::endl;
    std::cout << "  " << program_name << " --use-after-free 128" << std::endl;
}

int main(int argc, char* argv[])
{
    std::cout << "=== Crash Demonstration Tool ===" << std::endl;
    std::cout << "This tool demonstrates common memory-related bugs for "
                 "debugging purposes."
              << std::endl;
    std::cout << "WARNING: These operations will likely crash the program!"
              << std::endl;
    std::cout << std::endl;

    if (argc < 2) {
        show_usage(argv[0]);
        return 1;
    }

    std::string command = argv[1];

    if (command == "--help") {
        show_usage(argv[0]);
        return 0;
    } else if (command == "--buffer-overflow") {
        if (argc != 4) {
            std::cout
                << "Error: --buffer-overflow requires size and overflow arguments"
                << std::endl;
            show_usage(argv[0]);
            return 1;
        }

        size_t size = std::atoi(argv[2]);
        size_t overflow = std::atoi(argv[3]);

        if (size == 0) {
            std::cout << "Error: Buffer size must be greater than 0" << std::endl;
            return 1;
        }

        std::cout << "Triggering buffer overflow..." << std::endl;
        BufferUtils::demonstrate_buffer_overflow(size, overflow);
    } else if (command == "--buffer-underflow") {
        if (argc != 4) {
            std::cout
                << "Error: --buffer-underflow requires size and underflow arguments"
                << std::endl;
            show_usage(argv[0]);
            return 1;
        }

        size_t size = std::atoi(argv[2]);
        size_t underflow = std::atoi(argv[3]);

        if (size == 0) {
            std::cout << "Error: Buffer size must be greater than 0" << std::endl;
            return 1;
        }

        std::cout << "Triggering buffer underflow..." << std::endl;
        BufferUtils::demonstrate_buffer_underflow(size, underflow);
    } else if (command == "--double-free") {
        if (argc != 3) {
            std::cout << "Error: --double-free requires size argument" << std::endl;
            show_usage(argv[0]);
            return 1;
        }

        size_t size = std::atoi(argv[2]);

        if (size == 0) {
            std::cout << "Error: Memory size must be greater than 0" << std::endl;
            return 1;
        }

        std::cout << "Triggering double free..." << std::endl;
        MemoryManager::demonstrate_double_free(size);
    } else if (command == "--use-after-free") {
        if (argc != 3) {
            std::cout << "Error: --use-after-free requires size argument"
                      << std::endl;
            show_usage(argv[0]);
            return 1;
        }

        size_t size = std::atoi(argv[2]);

        if (size == 0) {
            std::cout << "Error: Memory size must be greater than 0" << std::endl;
            return 1;
        }

        std::cout << "Triggering use after free..." << std::endl;
        MemoryManager::demonstrate_use_after_free(size);
    } else {
        std::cout << "Error: Unknown command '" << command << "'" << std::endl;
        show_usage(argv[0]);
        return 1;
    }

    std::cout << "Program completed successfully (no crash occurred)."
              << std::endl;
    return 0;
}
