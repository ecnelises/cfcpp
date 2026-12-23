#include <cstdio>
#include <numeric>
#include <stdckdint.h>

namespace {
using S = long long;
using U = unsigned long long;

template <class T> void print(T value) {
  std::printf("%llx ", static_cast<U>(value));
}

template <class T> void saturate(T a, T b) {
  print(std::saturating_add(a, b));
  print(std::saturating_sub(a, b));
  print(std::saturating_mul(a, b));
  print(b != 0 ? std::saturating_div(a, b) : T(0));
  print(std::midpoint(a, b));
}

template <class R, class A, class B> void check(A a, B b) {
  R value;
  bool add = ckd_add(&value, a, b);
  print(value);
  bool sub = ckd_sub(&value, a, b);
  print(value);
  bool mul = ckd_mul(&value, a, b);
  print(value);
  print(int(add) + 2 * int(sub) + 4 * int(mul));
}
} // namespace
int main() {
  U a, b;
  while (std::scanf("%llx %llx", &a, &b) == 2) {
    S x = static_cast<S>(a);
    S y = static_cast<S>(b);
    saturate(a, b);
    saturate(x, y);
    check<S>(x, y);
    check<U>(a, b);
    check<S>(x, b);
    check<U>(a, y);
    check<short>(x, b);
    check<unsigned>(a, y);
    print(std::saturating_cast<S>(a));
    print(std::saturating_cast<U>(x));
    print(std::saturating_cast<int>(y));
    print(std::saturating_cast<unsigned char>(b));
    print(std::gcd(x, b));
    print(std::lcm(static_cast<int>(x), U(static_cast<unsigned>(b))));
    std::printf("\n");
  }
}
