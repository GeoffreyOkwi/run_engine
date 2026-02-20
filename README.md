# Multithreaded Memory Allocator in C++

A custom fixed-block memory allocator implemented in C++ with thread-safe and per-thread scalable architectures. Benchmarked against standard `new/delete` to evaluate performance under multithreaded workloads.

---

## 🚀 Project Overview

This project explores memory management design and multithreading performance by implementing:

- Fixed-block memory pool
- Mutex-protected thread-safe allocator
- Per-thread scalable memory pools
- Benchmark harness for performance comparison

---

## 📊 Benchmark Results

Tested with 1,000,000 allocations.

MemoryPool time:              12 ms  
new/delete time:              88 ms  
Thread-safe MemoryPool time:  72 ms  
Per-thread MemoryPool time:    8 ms

### Key Observations

- Standard `new/delete` introduces significant overhead.
- Mutex-protected allocator suffers from contention.
- Per-thread allocator eliminates locking overhead and scales efficiently across cores.

---

## 🧠 Architecture

Per-thread design:

Thread 1 → Pool 1  
Thread 2 → Pool 2  
Thread 3 → Pool 3  
Thread 4 → Pool 4

Each thread maintains its own memory pool, removing shared lock contention.

---

## 🛠 Build Instructions

```bash
mkdir build
cd build
cmake ..
cmake --build .