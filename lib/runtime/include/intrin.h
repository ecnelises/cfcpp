#pragma once
#include <atomic>

// Compiler barriers used by programs that support <intrin.h>. CFIR
// currently represents both kinds of signal fence by a full fence.
extern "C" inline void _ReadBarrier() {
  std::atomic_signal_fence(std::memory_order_acquire);
}
extern "C" inline void _WriteBarrier() {
  std::atomic_signal_fence(std::memory_order_release);
}
extern "C" inline void _ReadWriteBarrier() {
  std::atomic_signal_fence(std::memory_order_seq_cst);
}
