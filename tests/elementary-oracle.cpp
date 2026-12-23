#include <bit>
#include <cmath>
#include <cstdio>

using Word = unsigned long long;
void emit(double result) { std::printf("%llx ", std::bit_cast<Word>(result)); }

int main() {
  Word a, b, c;
  while (std::scanf("%llx %llx %llx", &a, &b, &c) == 3) {
    double x = std::bit_cast<double>(a);
    double y = std::bit_cast<double>(b);
    double z = std::bit_cast<double>(c);
#if defined(CF_TEST_TRIG)
    emit(std::sin(x));
    emit(std::cos(x));
    emit(std::tan(x));
    emit(std::atan(x));
    emit(std::atan2(y, x));
    emit(std::asin(z));
    emit(std::acos(z));
#else
    emit(std::exp(x));
    emit(std::exp2(x));
    emit(std::expm1(x));
    emit(std::log(y));
    emit(std::log2(y));
    emit(std::log10(y));
    emit(std::log1p(z));
#endif
    std::puts("");
  }
}
