cmake_minimum_required(VERSION 3.16)

project(crasher VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set build type to Debug by default for better debugging
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# Always generate g2 debug info for all build types
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g2")

# Compiler flags (without overriding debug info)
set(CMAKE_CXX_FLAGS_DEBUG "-O0 -Wall -Wextra")
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")

# Function to extract debug info from binaries
function(extract_debug_info target)
    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} --only-keep-debug $<TARGET_FILE:${target}> $<TARGET_FILE:${target}>.debug
        COMMAND ${CMAKE_OBJCOPY} --strip-debug $<TARGET_FILE:${target}>
        COMMAND ${CMAKE_OBJCOPY} --add-gnu-debuglink=$<TARGET_FILE:${target}>.debug $<TARGET_FILE:${target}>
        COMMENT "Extracting debug info from ${target}"
    )
endfunction()

# Find objcopy tool
find_program(CMAKE_OBJCOPY objcopy)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Create static library (buffer_utils)
add_library(buffer_utils_static STATIC
    lib/buffer_utils.cpp
)

target_include_directories(buffer_utils_static PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

# Create shared/dynamic library (memory_manager)
add_library(memory_manager_shared SHARED
    lib/memory_manager.cpp
)

target_include_directories(memory_manager_shared PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

# Set properties for the shared library
set_target_properties(memory_manager_shared PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
)

# Create the main executable
add_executable(crasher
    src/main.cpp
)

# Link libraries to the executable
target_link_libraries(crasher
    buffer_utils_static      # Static library
    memory_manager_shared    # Dynamic library
)

# Extract debug info from all targets if objcopy is available
if(CMAKE_OBJCOPY)
    extract_debug_info(crasher)
    extract_debug_info(memory_manager_shared)
    message(STATUS "Debug info extraction: ENABLED")
else()
    message(WARNING "objcopy not found - debug info will not be extracted")
endif()

# Enable AddressSanitizer for debugging (optional, can be enabled with -DUSE_ASAN=ON)
option(USE_ASAN "Enable AddressSanitizer" OFF)
if(USE_ASAN)
    target_compile_options(crasher PRIVATE -fsanitize=address -fno-omit-frame-pointer)
    target_link_options(crasher PRIVATE -fsanitize=address)
endif()

# Enable Valgrind-friendly debugging
option(USE_VALGRIND "Enable Valgrind-friendly flags" OFF)
if(USE_VALGRIND)
    target_compile_options(crasher PRIVATE -O1)
endif()

# Installation rules
install(TARGETS crasher buffer_utils_static memory_manager_shared
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

install(DIRECTORY include/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
)

# Install debug files if they exist
if(CMAKE_OBJCOPY)
    install(FILES 
        ${CMAKE_BINARY_DIR}/crasher.debug
        ${CMAKE_BINARY_DIR}/libmemory_manager_shared.so.${PROJECT_VERSION}.debug
        DESTINATION lib/debug
        OPTIONAL
    )
endif()

# Print some useful information
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
if(USE_ASAN)
    message(STATUS "AddressSanitizer: ENABLED")
else()
    message(STATUS "AddressSanitizer: DISABLED (use -DUSE_ASAN=ON to enable)")
endif()
