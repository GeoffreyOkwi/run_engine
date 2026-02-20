#pragma once

#include <vector>
#include <memory>
#include "runtime/MemoryPool.h"

#pragma once

#include <mutex>
#include "runtime/MemoryPool.h"

namespace allocator {

    class ThreadSafeMemoryPool {
    public:
        ThreadSafeMemoryPool(size_t blockSize, size_t blockCount)
            : m_pool(blockSize, blockCount) {}

        void* allocate() {
            std::lock_guard<std::mutex> lock(m_mutex);
            return m_pool.allocate();
        }

        void deallocate(void* ptr) {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_pool.deallocate(ptr);
        }

    private:
        runtime::MemoryPool m_pool;
        std::mutex m_mutex;
    };

} // namespace allocator