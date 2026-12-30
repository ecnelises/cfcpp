#pragma once
#ifdef __x86_64__
#include <__cf/cpuid>
#endif
extern "C++" {
#include <__cf/wide_product>
#include <atomic>

// Compiler barriers. A signal fence never synchronizes guest threads.
extern "C" inline void _ReadBarrier() {
  std::atomic_signal_fence(std::memory_order_acquire);
}
extern "C" inline void _WriteBarrier() {
  std::atomic_signal_fence(std::memory_order_release);
}
extern "C" inline void _ReadWriteBarrier() {
  std::atomic_signal_fence(std::memory_order_seq_cst);
}
}
