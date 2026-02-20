#include "runtime/MemoryPool.h"

#include <cstdlib>
#include <iostream>
#include <new>

namespace runtime {

    MemoryPool::MemoryPool(std::size_t blockSize,
                       std::size_t blockCount,
                       std::size_t alignment)
    : m_blockSize(blockSize),
      m_blockCount(blockCount),
      m_alignment(alignment),
      m_memoryStart(nullptr),
      m_freeListHead(nullptr),
      m_usedBlocks(0),
      m_allocationCount(0),
      m_deallocationCount(0)

    {
        // Ensure block can hold free-list pointer
        if (m_blockSize < sizeof(void*)) {
            m_blockSize = sizeof(void*);
        }

        // Align block size to alignment boundary
        m_blockSize = (m_blockSize + (m_alignment - 1)) & ~(m_alignment - 1);

        // Allocate one large contiguous block
        m_memoryStart = std::malloc(m_blockSize * m_blockCount);
        if (!m_memoryStart) {
            throw std::bad_alloc();
        }

        initializeFreeList();

        std::cout << "MemoryPool created at address: 0x"
                  << std::hex << reinterpret_cast<std::uintptr_t>(m_memoryStart)
                  << std::dec << "\n";
    }

    MemoryPool::~MemoryPool()
    {
        std::free(m_memoryStart);
    }

    void MemoryPool::initializeFreeList()
    {
        char* currentBlock = reinterpret_cast<char*>(m_memoryStart);

        for (std::size_t i = 0; i < m_blockCount - 1; ++i) {
            char* nextBlock = currentBlock + m_blockSize;
            *reinterpret_cast<void**>(currentBlock) = nextBlock;
            currentBlock = nextBlock;
        }

        // Last block points to nullptr
        *reinterpret_cast<void**>(currentBlock) = nullptr;

        m_freeListHead = m_memoryStart;
    }

    void* MemoryPool::allocate()
    {
        if (!m_freeListHead) {
            std::cerr << "MemoryPool exhausted!\n";
            return nullptr;
        }

        void* allocatedBlock = m_freeListHead;
        m_freeListHead = *reinterpret_cast<void**>(m_freeListHead);

        ++m_usedBlocks;
        ++m_allocationCount;

        return allocatedBlock;
    }

    void MemoryPool::deallocate(void* ptr)
    {
        if (!ptr) return;

        *reinterpret_cast<void**>(ptr) = m_freeListHead;
        m_freeListHead = ptr;

        --m_usedBlocks;
        ++m_deallocationCount;
    }

} // namespace runtime