cmake_minimum_required(VERSION 3.16)

project(FileCompressionSystem)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find ZLIB Library
find_package(ZLIB REQUIRED)

# Find Thread Library
find_package(Threads REQUIRED)

# Create Executable
add_executable(FileCompressionSystem

    main.cpp

    src/thread_pool.cpp

)

# Include Header Files
target_include_directories(FileCompressionSystem PRIVATE include)

# Link Required Libraries
target_link_libraries(FileCompressionSystem

    ZLIB::ZLIB

    Threads::Threads

)