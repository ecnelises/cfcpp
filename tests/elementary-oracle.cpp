#include <bit>
#include <cmath>
#include <cstdio>
#if defined(CF_QUAD_REFERENCE)
#include <quadmath.h>
#endif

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
#elif defined(CF_TEST_POLYNOMIAL)
    unsigned n = unsigned(x), m = unsigned(y);
    double t = std::abs(z) > 1 ? 1 : z;
    emit(std::hermite(n, z));
    emit(std::laguerre(n, std::abs(z)));
    emit(std::assoc_laguerre(n, m, std::abs(z)));
    emit(std::legendre(n, t));
    emit(std::assoc_legendre(n, m, t));
    emit(std::sph_legendre(n, m, z));
#elif defined(CF_TEST_SPECIAL)
    emit(std::beta(x, y));
    emit(std::expint(z));
    emit(std::riemann_zeta(z));
#elif defined(CF_TEST_ELLIPTIC)
    emit(std::comp_ellint_1(x));
    emit(std::comp_ellint_2(x));
    emit(std::comp_ellint_3(x, y));
    emit(std::ellint_1(x, z));
    emit(std::ellint_2(x, z));
    emit(std::ellint_3(x, y, z));
#elif defined(CF_TEST_POWER)
    emit(std::pow(x, y));
    emit(std::cbrt(x));
    emit(std::sinh(z));
    emit(std::cosh(z));
    emit(std::tanh(z));
    emit(std::asinh(z));
    double a = std::fabs(x);
    emit(std::acosh(a < 1 ? a + 1 : a));
    emit(std::atanh(std::fabs(z) < 1 ? z : z / (1 + std::fabs(z))));
#elif defined(CF_QUAD_REFERENCE)
    emit(erfq(x));
    emit(erfcq(x));
    emit(tgammaq(y));
    emit(lgammaq(y));
    emit(lgammaq(z));
#elif defined(CF_TEST_GAMMA)
    emit(std::erf(x));
    emit(std::erfc(x));
    emit(std::tgamma(y));
    emit(std::lgamma(y));
    emit(std::lgamma(z));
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
