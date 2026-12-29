#pragma once
extern "C++" {
#if __cplusplus >= 202603L
#include <__cf/integer_arithmetic>
#include <__cf/version_stdckdint>
#define __STDC_VERSION_STDCKDINT_H__ 202311L

template <class R, class A, class B> bool ckd_add(R *result, A a, B b) {
  using namespace std::__cf_numeric;
  static_assert(Integer<R> && Integer<A> && Integer<B>);
  Exact value = combine(expand(a), expand(b), false);
  return value.store(result);
}

template <class R, class A, class B> bool ckd_sub(R *result, A a, B b) {
  using namespace std::__cf_numeric;
  static_assert(Integer<R> && Integer<A> && Integer<B>);
  Exact value = combine(expand(a), expand(b), true);
  return value.store(result);
}

template <class R, class A, class B> bool ckd_mul(R *result, A a, B b) {
  using namespace std::__cf_numeric;
  static_assert(Integer<R> && Integer<A> && Integer<B>);
  Exact value = multiply(expand(a), expand(b));
  return value.store(result);
}
#endif
}
