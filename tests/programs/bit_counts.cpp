#include <bit>
#include <cstdio>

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
