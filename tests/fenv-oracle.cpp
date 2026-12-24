// Compare both the result representation and the accumulated flags.
#include <bit>
#include <cfenv>
#include <cmath>
#include <cstdio>

#pragma STDC FENV_ACCESS ON

template <class T> void emit(T value) {
  int flags = std::fetestexcept(FE_ALL_EXCEPT);
  unsigned state = unsigned(bool(flags & FE_INVALID)) |
                   (unsigned(bool(flags & FE_DIVBYZERO)) << 1) |
                   (unsigned(bool(flags & FE_OVERFLOW)) << 2) |
                   (unsigned(bool(flags & FE_UNDERFLOW)) << 3) |
                   (unsigned(bool(flags & FE_INEXACT)) << 4);
  if constexpr (sizeof(T) == 4)
    std::printf("%x/%x ", std::bit_cast<unsigned>(value), state);
  else
    std::printf("%llx/%x ", std::bit_cast<unsigned long long>(value), state);
}

template <class T> void sample(T x, T y, T z, int shift) {
  std::feclearexcept(FE_ALL_EXCEPT);
  emit(x + y);
  std::feclearexcept(FE_ALL_EXCEPT);
  emit(x - y);
  std::feclearexcept(FE_ALL_EXCEPT);
  emit(x * y);
  std::feclearexcept(FE_ALL_EXCEPT);
  emit(x / (y ? y : T(1)));
  std::feclearexcept(FE_ALL_EXCEPT);
  emit(std::sqrt(std::fabs(x)));
  std::feclearexcept(FE_ALL_EXCEPT);
  emit(static_cast<float>(x));
  std::feclearexcept(FE_ALL_EXCEPT);
  emit(std::nearbyint(x));
  std::feclearexcept(FE_ALL_EXCEPT);
  emit(std::rint(x));
  std::feclearexcept(FE_ALL_EXCEPT);
  emit(std::scalbn(x, shift));
  std::feclearexcept(FE_ALL_EXCEPT);
  emit(std::fma(x, y, z));
  std::putchar('\n');
}
int main() {
  unsigned long long a, b, c;
  unsigned width;
  int shift;
  int modes[] = {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO};
  while (std::scanf("%u %llx %llx %llx %d", &width, &a, &b, &c, &shift) == 5) {
    for (int mode : modes) {
      if (std::fesetround(mode))
        return 1;
      if (width == 32)
        sample(std::bit_cast<float>(unsigned(a)),
               std::bit_cast<float>(unsigned(b)),
               std::bit_cast<float>(unsigned(c)), shift);
      else
        sample(std::bit_cast<double>(a), std::bit_cast<double>(b),
               std::bit_cast<double>(c), shift);
    }
  }
}
