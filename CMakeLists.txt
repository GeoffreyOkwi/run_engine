cmake_minimum_required(VERSION 3.25)

project(run_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Runtime library
add_library(runtime
        src/MemoryPool.cpp
)

target_include_directories(runtime PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Main executable
add_executable(run_engine
        src/main.cpp
)

target_link_libraries(run_engine PRIVATE runtime)
