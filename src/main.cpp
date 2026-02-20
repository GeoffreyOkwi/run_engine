#include <iostream>
#include <chrono>
#include <vector>
#include <thread>

#include "runtime/MemoryPool.h"
#include "allocator/ThreadSafeMemoryPool.h"
#include "allocator/PerThreadMemoryPool.h"

// ------------------------------------------------------------
// Single-thread MemoryPool benchmark
// ------------------------------------------------------------
void benchmark_memory_pool()
{
    runtime::MemoryPool pool(32, 1000000);

    auto start = std::chrono::high_resolution_clock::now();

    std::vector<void*> ptrs;
    ptrs.reserve(1000000);

    for (int i = 0; i < 1000000; ++i)
        ptrs.push_back(pool.allocate());

    for (void* p : ptrs)
        pool.deallocate(p);

    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "MemoryPool time: "
              << duration.count() << " ms\n";
}

// ------------------------------------------------------------
// Standard new/delete benchmark
// ------------------------------------------------------------
void benchmark_new_delete()
{
    auto start = std::chrono::high_resolution_clock::now();

    std::vector<void*> ptrs;
    ptrs.reserve(1000000);

    for (int i = 0; i < 1000000; ++i)
        ptrs.push_back(::operator new(32));

    for (void* p : ptrs)
        ::operator delete(p);

    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "new/delete time: "
              << duration.count() << " ms\n";
}

// ------------------------------------------------------------
// Thread-safe MemoryPool benchmark
// ------------------------------------------------------------
void benchmark_thread_safe_pool() {
    allocator::ThreadSafeMemoryPool pool(32, 1000000);

    auto start = std::chrono::high_resolution_clock::now();

    const int threadCount = 4;
    const int allocationsPerThread = 250000;

    std::vector<std::thread> threads;

    for (int t = 0; t < threadCount; ++t)
    {
        threads.emplace_back([&]()
        {
            std::vector<void*> ptrs;
            ptrs.reserve(allocationsPerThread);

            for (int i = 0; i < allocationsPerThread; ++i)
                ptrs.push_back(pool.allocate());

            for (void* p : ptrs)
                pool.deallocate(p);
        });
    }

    for (auto& th : threads)
        th.join();

    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "Thread-safe MemoryPool time: "
              << duration.count() << " ms\n";
}

void benchmark_per_thread_pool()
{
    const int threadCount = 4;
    const int allocationsPerThread = 250000;

    allocator::PerThreadMemoryPool pool(
        32,
        allocationsPerThread,
        threadCount
    );

    auto start = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> threads;

    for (int t = 0; t < threadCount; ++t)
    {
        threads.emplace_back([&, t]()
        {
            std::vector<void*> ptrs;
            ptrs.reserve(allocationsPerThread);

            for (int i = 0; i < allocationsPerThread; ++i)
                ptrs.push_back(pool.allocate(t));

            for (void* p : ptrs)
                pool.deallocate(t, p);
        });
    }

    for (auto& th : threads)
        th.join();

    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "Per-thread MemoryPool time: "
              << duration.count() << " ms\n";
}

// ------------------------------------------------------------
// Entry point
// ------------------------------------------------------------
int main()
{
    std::cout << "Running benchmarks...\n\n";

    benchmark_memory_pool();
    benchmark_new_delete();
    benchmark_thread_safe_pool();
    benchmark_per_thread_pool();
    return 0;
}