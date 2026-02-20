#pragma once

#include <cstddef>
#include <cstdint>

namespace runtime {

    class MemoryPool {
    public:
        MemoryPool(std::size_t blockSize,
                   std::size_t blockCount,
                   std::size_t alignment = 16);

        ~MemoryPool();   // <-- THIS LINE MUST EXIST

        void* allocate();
        void deallocate(void* ptr);

        std::size_t getBlockSize() const noexcept { return m_blockSize; }
        std::size_t getBlockCount() const noexcept { return m_blockCount; }
        std::size_t getUsedBlocks() const noexcept { return m_usedBlocks; }
        std::size_t getFreeBlocks() const noexcept { return m_blockCount - m_usedBlocks; }
        std::size_t getAllocationCount() const noexcept { return m_allocationCount; }
        std::size_t getDeallocationCount() const noexcept { return m_deallocationCount; }

    private:
        void initializeFreeList();

        std::size_t m_blockSize;
        std::size_t m_blockCount;
        std::size_t m_alignment;
        std::size_t m_usedBlocks;
        std::size_t m_allocationCount;
        std::size_t m_deallocationCount;

        void* m_memoryStart;
        void* m_freeListHead;
    };
} // namespace runtime