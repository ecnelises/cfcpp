#pragma once
extern "C++" {
#if __cplusplus >= 202603L
#include <__cf/version_stdbit>
#include <bit>

#define __STDC_VERSION_STDBIT_H__ 202311L
#define __STDC_ENDIAN_LITTLE__ 1234
#define __STDC_ENDIAN_BIG__ 4321
#define __STDC_ENDIAN_NATIVE__ __STDC_ENDIAN_LITTLE__

// [stdbit.h.syn] The suffixed functions convert to the named width before
// counting. A first position is one-based, with zero denoting no match.
#define __CF_BITS_COUNT(T) unsigned
#define __CF_BITS_BOOL(T) bool
#define __CF_BITS_VALUE(T) T
#define __CF_BITS_FIXED(Name, Ret, T, Suffix)                                  \
  inline Ret(T) Name##_##Suffix(T x) { return Name(x); }
#define __CF_BITS(Name, Ret, Expr)                                             \
  template <class T> Ret(T) Name(T x) {                                        \
    static_assert(std::__bit_unsigned<std::remove_cv_t<T>>);                   \
    return Expr;                                                               \
  }                                                                            \
  __CF_BITS_FIXED(Name, Ret, unsigned char, uc)                                \
  __CF_BITS_FIXED(Name, Ret, unsigned short, us)                               \
  __CF_BITS_FIXED(Name, Ret, unsigned int, ui)                                 \
  __CF_BITS_FIXED(Name, Ret, unsigned long, ul)                                \
  __CF_BITS_FIXED(Name, Ret, unsigned long long, ull)

__CF_BITS(stdc_leading_zeros, __CF_BITS_COUNT, std::countl_zero(x))
__CF_BITS(stdc_leading_ones, __CF_BITS_COUNT, std::countl_one(x))
__CF_BITS(stdc_trailing_zeros, __CF_BITS_COUNT, std::countr_zero(x))
__CF_BITS(stdc_trailing_ones, __CF_BITS_COUNT, std::countr_one(x))
__CF_BITS(stdc_first_leading_zero, __CF_BITS_COUNT,
          static_cast<T>(~x) ? 1 + std::countl_one(x) : 0)
__CF_BITS(stdc_first_leading_one, __CF_BITS_COUNT,
          x ? 1 + std::countl_zero(x) : 0)
__CF_BITS(stdc_first_trailing_zero, __CF_BITS_COUNT,
          static_cast<T>(~x) ? 1 + std::countr_one(x) : 0)
__CF_BITS(stdc_first_trailing_one, __CF_BITS_COUNT,
          x ? 1 + std::countr_zero(x) : 0)
__CF_BITS(stdc_count_zeros, __CF_BITS_COUNT, sizeof(T) * 8 - std::popcount(x))
__CF_BITS(stdc_count_ones, __CF_BITS_COUNT, std::popcount(x))
__CF_BITS(stdc_has_single_bit, __CF_BITS_BOOL, std::has_single_bit(x))
__CF_BITS(stdc_bit_width, __CF_BITS_COUNT, std::bit_width(x))
__CF_BITS(stdc_bit_floor, __CF_BITS_VALUE, std::bit_floor(x))
__CF_BITS(stdc_bit_ceil, __CF_BITS_VALUE, std::bit_ceil(x))

#undef __CF_BITS
#undef __CF_BITS_FIXED
#undef __CF_BITS_VALUE
#undef __CF_BITS_BOOL
#undef __CF_BITS_COUNT
#endif
}
