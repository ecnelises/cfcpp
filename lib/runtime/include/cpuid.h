#pragma once
#ifndef __x86_64__
#error "<cpuid.h> requires an x86-64 target"
#else
#include <__cf/cpuid>
extern "C++" {
// Use reference parameters for the register outputs so each argument
// is evaluated once and the two-argument Microsoft form remains usable.
template <class A, class B, class C, class D>
inline void __cpuid_count(unsigned __leaf, unsigned __subleaf, A &__a, B &__b,
                          C &__c, D &__d) {
  int __info[4];
  __cpuidex(__info, static_cast<int>(__leaf), static_cast<int>(__subleaf));
  __a = __info[0];
  __b = __info[1];
  __c = __info[2];
  __d = __info[3];
}
template <class A, class B, class C, class D>
inline void __cpuid(unsigned __leaf, A &__a, B &__b, C &__c, D &__d) {
  __cpuid_count(__leaf, 0, __a, __b, __c, __d);
}

inline unsigned __get_cpuid_max(unsigned __leaf, unsigned *__signature) {
  int __info[4];
  // Each CPUID namespace reports its limit in its first leaf.
  __cpuid(__info, static_cast<int>(__leaf & 0xc0000000u));
  if (__signature)
    *__signature = __info[1];
  return __info[0];
}
inline int __get_cpuid_count(unsigned __leaf, unsigned __subleaf, unsigned *__a,
                             unsigned *__b, unsigned *__c, unsigned *__d) {
  unsigned __limit = __get_cpuid_max(__leaf, nullptr);
  if (!__limit || __leaf > __limit)
    return 0;
  __cpuid_count(__leaf, __subleaf, *__a, *__b, *__c, *__d);
  return 1;
}
inline int __get_cpuid(unsigned __leaf, unsigned *__a, unsigned *__b,
                       unsigned *__c, unsigned *__d) {
  return __get_cpuid_count(__leaf, 0, __a, __b, __c, __d);
}
}
#endif
