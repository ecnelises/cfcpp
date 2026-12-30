#pragma once
#ifdef __x86_64__
#include <__cf/cpuid>
#if defined(_WIN32) && defined(_MSC_EXTENSIONS)
extern "C" __declspec(noreturn) void __fastfail(unsigned int);
extern "C" {
// Widths are fixed by the Windows ABI. The compiler recognizes these
// declarations only in Microsoft extension mode.
#define __CF_INTERLOCKED(T, S)                                                 \
  T _InterlockedExchange##S(volatile T *, T);                                  \
  T _InterlockedCompareExchange##S(volatile T *, T, T);                        \
  T _InterlockedExchangeAdd##S(volatile T *, T);                               \
  T _InterlockedAnd##S(volatile T *, T);                                       \
  T _InterlockedOr##S(volatile T *, T);                                        \
  T _InterlockedXor##S(volatile T *, T);
__CF_INTERLOCKED(char, 8)
__CF_INTERLOCKED(short, 16)
__CF_INTERLOCKED(long, )
__CF_INTERLOCKED(long long, 64)
#undef __CF_INTERLOCKED
short _InterlockedIncrement16(volatile short *);
short _InterlockedDecrement16(volatile short *);
long _InterlockedIncrement(volatile long *);
long _InterlockedDecrement(volatile long *);
long long _InterlockedIncrement64(volatile long long *);
long long _InterlockedDecrement64(volatile long long *);
void *_InterlockedCompareExchangePointer(void *volatile *, void *, void *);
void *_InterlockedExchangePointer(void *volatile *, void *);
char __iso_volatile_load8(const volatile char *);
short __iso_volatile_load16(const volatile short *);
int __iso_volatile_load32(const volatile int *);
long long __iso_volatile_load64(const volatile long long *);
void __iso_volatile_store8(volatile char *, char);
void __iso_volatile_store16(volatile short *, short);
void __iso_volatile_store32(volatile int *, int);
void __iso_volatile_store64(volatile long long *, long long);
}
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
