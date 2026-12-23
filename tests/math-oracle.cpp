// Feed identical finite operands to the target and reference libraries.
#include <bit>
#include <cmath>
#include <cstdio>

template <class T> void emit(T x) {
  if constexpr (sizeof(T) == 4)
    std::printf("%x ", std::bit_cast<unsigned>(x));
  else
    std::printf("%llx ", std::bit_cast<unsigned long long>(x));
}

template <class T> void sample(T x, T y, T z, int shift) {
  T fused = std::fma(x, y, z);
  T product = x * y;
  T residual = std::isfinite(product) ? std::fma(x, y, -product) : T(0);
  if (y == 0)
    y = T(1);
  emit(std::sqrt(std::fabs(x)));
  emit(std::floor(x));
  emit(std::ceil(x));
  emit(std::round(x));
  emit(std::trunc(x));
  emit(std::nextafter(x, y));
  emit(std::copysign(x, y));
  emit(std::scalbn(x, shift));
  emit(std::fmod(x, y));
  emit(std::remainder(x, y));
  int quo = 0;
  emit(std::remquo(x, y, &quo));
  std::printf("%d ", quo % 8);
  T integral;
  emit(std::modf(x, &integral));
  emit(integral);
  int exp = 0;
  emit(std::frexp(x, &exp));
  std::printf("%d ", exp);
  emit(std::nearbyint(x));
  emit(std::rint(x));
  emit(fused);
  emit(residual);
  std::putchar('\n');
}

int main() {
  unsigned long long a, b, c;
  unsigned width;
  int shift;
  while (std::scanf("%u %llx %llx %llx %d", &width, &a, &b, &c, &shift) == 5) {
    if (width == 32)
      sample(std::bit_cast<float>(unsigned(a)),
             std::bit_cast<float>(unsigned(b)),
             std::bit_cast<float>(unsigned(c)), shift);
    else
      sample(std::bit_cast<double>(a), std::bit_cast<double>(b),
             std::bit_cast<double>(c), shift);
  }
}
