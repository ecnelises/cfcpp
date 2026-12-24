#include <bit>
#include <cstdio>
#if __cplusplus >= 202603L
#include <stdbit.h>
#endif

namespace {
template <class T> bool check(T x) {
  constexpr int width = sizeof(T) * 8;
  int low = width;
  int high = width;
  int ones = 0;
  for (int i = 0; i < width; ++i)
    if ((x >> i) & 1u) {
      if (ones == 0)
        low = i;
      high = width - 1 - i;
      ++ones;
    }
  T y = static_cast<T>(~x);
#if __cplusplus >= 202603L
  unsigned leading = ones ? high + 1 : 0;
  unsigned trailing = ones ? low + 1 : 0;
  if (stdc_leading_zeros(x) != high || stdc_trailing_zeros(x) != low ||
      stdc_leading_ones(y) != high || stdc_trailing_ones(y) != low ||
      stdc_count_ones(x) != ones || stdc_count_zeros(y) != ones ||
      stdc_first_leading_one(x) != leading ||
      stdc_first_leading_zero(y) != leading ||
      stdc_first_trailing_one(x) != trailing ||
      stdc_first_trailing_zero(y) != trailing ||
      stdc_has_single_bit(x) != (ones == 1) ||
      stdc_bit_width(x) != width - high)
    return false;
  T floor = ones ? static_cast<T>(1ull << (width - high - 1)) : 0;
  if (stdc_bit_floor(x) != floor)
    return false;
  if (ones < 2 || high) {
    T ceil = ones == 0 ? 1 : ones == 1 ? floor : static_cast<T>(floor << 1);
    if (stdc_bit_ceil(x) != ceil)
      return false;
  }
#endif
  return std::countr_zero(x) == low && std::countl_zero(x) == high &&
         std::popcount(x) == ones && std::countr_one(y) == low &&
         std::countl_one(y) == high && std::popcount(y) == width - ones;
}
} // namespace
int main() {
  for (unsigned i = 0; i < 256; ++i)
    if (!check(static_cast<unsigned char>(i)))
      return 1;
  unsigned long long state = 4950;
  for (unsigned i = 0; i < 65536; ++i) {
    if (!check(static_cast<unsigned short>(i)))
      return 2;
    state = state * 6364136223846793005ull + 1442695040888963407ull;
    auto x = (state << (i % 53)) >> ((i >> 5) % 47);
    if (!check(static_cast<unsigned>(x)))
      return 3;
    if (!check(x))
      return 4;
  }
  std::puts("196864 bit count inputs");
}
