#pragma once
#ifdef __x86_64__
#include <__cf/cpuid>
#if defined(_WIN32) && defined(_MSC_EXTENSIONS)
extern "C" __declspec(noreturn) void __fastfail(unsigned int);
#endif
#if __has_builtin(__builtin_ia32_rdtsc) && __has_builtin(__builtin_ia32_rdtscp)
extern "C" inline unsigned long long __rdtsc() {
  return __builtin_ia32_rdtsc();
}
extern "C" inline unsigned long long __rdtscp(unsigned int *__aux) {
  return __builtin_ia32_rdtscp(__aux);
}
#endif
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
