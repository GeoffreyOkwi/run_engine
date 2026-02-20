#pragma once

#include <vector>
#include <memory>
#include "runtime/MemoryPool.h"

namespace allocator {

    class PerThreadMemoryPool {
    public:
        PerThreadMemoryPool(size_t blockSize,
                            size_t blocksPerThread,
                            size_t threadCount)
        {
            m_pools.reserve(threadCount);

            for (size_t i = 0; i < threadCount; ++i)
            {
                m_pools.emplace_back(
                    std::make_unique<runtime::MemoryPool>(
                        blockSize,
                        blocksPerThread
                    )
                );
            }
        }

        void* allocate(size_t threadIndex)
        {
            return m_pools[threadIndex]->allocate();
        }

        void deallocate(size_t threadIndex, void* ptr)
        {
            m_pools[threadIndex]->deallocate(ptr);
        }

    private:
        std::vector<std::unique_ptr<runtime::MemoryPool>> m_pools;
    };

} // namespace allocato