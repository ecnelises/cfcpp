#include <bit>
#include <cstdio>
#if defined(CF_QUAD_REFERENCE)
#include <quadmath.h>
using Complex = __complex128;
Complex make_complex(double a, double b) {
  Complex z;
  __real__ z = a;
  __imag__ z = b;
  return z;
}
#define EVALUATE(f, z) c##f##q(z)
#else
#include <complex>
using Complex = std::complex<double>;
Complex make_complex(double a, double b) { return Complex(a, b); }
#define EVALUATE(f, z) std::f(z)
#endif

using Word = unsigned long long;
void emit(double result) { std::printf("%llx ", std::bit_cast<Word>(result)); }
void emit(Complex z) {
#if defined(CF_QUAD_REFERENCE)
  emit(double(crealq(z)));
  emit(double(cimagq(z)));
#else
  emit(z.real());
  emit(z.imag());
#endif
}

int main() {
  Word a, b, c, d;
  while (std::scanf("%llx %llx %llx %llx", &a, &b, &c, &d) == 4) {
    Complex z =
        make_complex(std::bit_cast<double>(a), std::bit_cast<double>(b));
    Complex w =
        make_complex(std::bit_cast<double>(c), std::bit_cast<double>(d));
    emit(z * w);
    emit(z / w);
    emit(EVALUATE(sqrt, z));
    emit(EVALUATE(log, z));
    emit(EVALUATE(exp, z));
    emit(EVALUATE(sin, z));
    emit(EVALUATE(cos, z));
    emit(EVALUATE(tan, z));
    emit(EVALUATE(sinh, z));
    emit(EVALUATE(cosh, z));
    emit(EVALUATE(tanh, z));
    emit(EVALUATE(asin, z));
    emit(EVALUATE(acos, z));
    emit(EVALUATE(atan, z));
    emit(EVALUATE(asinh, z));
    emit(EVALUATE(acosh, z));
    emit(EVALUATE(atanh, z));
    std::puts("");
  }
}
