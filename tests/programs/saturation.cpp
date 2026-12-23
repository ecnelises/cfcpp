#include <cstdio>
#include <numeric>
#include <stdckdint.h>

// The entire oracle fits in int, including the largest byte product.
// Reduce modulo 256 explicitly, without narrowing the mathematical result.
namespace {
int clamp(int x, int low) {
  if (x < low)
    return low;
  if (x > low + 255)
    return low + 255;
  return x;
}
bool checked(int x, int low, bool overflow, int stored) {
  int remainder = (x - low) % 256;
  if (remainder < 0)
    remainder += 256;
  return overflow == (clamp(x, low) != x) && stored == remainder + low;
}
template <class T, class A, class B> bool verify_checked(A a, B b, int low) {
  T out = 0;
  int x = a;
  int y = b;
  bool failed = ckd_add(&out, a, b);
  if (!checked(x + y, low, failed, out))
    return false;
  failed = ckd_sub(&out, a, b);
  if (!checked(x - y, low, failed, out))
    return false;
  failed = ckd_mul(&out, a, b);
  return checked(x * y, low, failed, out);
}
template <class T> bool verify(int x, int y, int low) {
  T a = static_cast<T>(x);
  T b = static_cast<T>(y);
  return std::saturating_add(a, b) == clamp(x + y, low) &&
         std::saturating_sub(a, b) == clamp(x - y, low) &&
         std::saturating_mul(a, b) == clamp(x * y, low) &&
         (y == 0 || std::saturating_div(a, b) == clamp(x / y, low)) &&
         std::saturating_cast<T>(x * y) == clamp(x * y, low) &&
         std::midpoint(a, b) == x + (y - x) / 2 && verify_checked<T>(a, b, low);
}
} // namespace
int main() {
  using S = signed char;
  using U = unsigned char;
  int count = 0;
  for (int i = 0; i < 256; ++i) {
    for (int j = 0; j < 256; ++j) {
      S x = static_cast<S>(i - 128);
      U y = static_cast<U>(j);
      if (!verify<S>(i - 128, j - 128, -128) || !verify<U>(i, j, 0) ||
          !verify_checked<S>(x, y, -128) || !verify_checked<U>(x, y, 0) ||
          !verify_checked<S>(y, x, -128) || !verify_checked<U>(y, x, 0)) {
        std::printf("byte arithmetic mismatch: %d %d\n", i, j);
        return 1;
      }
      count += 2;
    }
  }
  std::printf("%d saturation pairs\n", count);
}
