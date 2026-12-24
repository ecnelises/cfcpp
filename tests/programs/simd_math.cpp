#include <bit>
#include <cmath>
#include <complex>
#include <cstdio>
#include <simd>

template <class T> using Vec = std::simd::vec<T, 2>;
using Complex = std::complex<double>;

template <class T> bool same(T lhs, T rhs) { return lhs == rhs; }
bool same(double lhs, double rhs) {
  return std::bit_cast<unsigned long long>(lhs) ==
         std::bit_cast<unsigned long long>(rhs);
}
bool same(Complex lhs, Complex rhs) {
  return same(lhs.real(), rhs.real()) && same(lhs.imag(), rhs.imag());
}

// Check the result type through deduction and compare floating components
// bit for bit. Each lane gets its own argument in the scalar invocation.
#define CHECK(VECTOR, SCALAR)                                                  \
  do {                                                                         \
    auto result = (VECTOR);                                                    \
    for (int j = 0; j < 2; ++j)                                                \
      if (!same(result[j], (SCALAR))) {                                        \
        std::puts(#VECTOR);                                                    \
        return 1;                                                              \
      }                                                                        \
    ++checks;                                                                  \
  } while (false)
#define CHECK1(NAME, X) CHECK(std::NAME(X), std::NAME(X[j]))
#define CHECK2(NAME, X, Y) CHECK(std::NAME(X, Y), std::NAME(X[j], Y[j]))
#define CHECK3(NAME, X, Y, Z)                                                  \
  CHECK(std::NAME(X, Y, Z), std::NAME(X[j], Y[j], Z[j]))

int main() {
  double q[] = {0.25, 0.5}, r[] = {0.625, 0.75}, u[] = {0.875, 0.125};
  Vec<double> x(q), y(r), z(u), a = x + 1.;
  Vec<int> power([](int i) { return 3 - 5 * i; });
  Vec<long> exponent(power);
  Vec<unsigned> n(2u), m(1u);
  int checks = 0;
  CHECK1(acos, x);
  CHECK1(asin, x);
  CHECK1(atan, x);
  CHECK2(atan2, x, y);
  CHECK1(cos, x);
  CHECK1(sin, x);
  CHECK1(tan, x);
  CHECK1(acosh, a);
  CHECK1(asinh, x);
  CHECK1(atanh, x);
  CHECK1(cosh, x);
  CHECK1(sinh, x);
  CHECK1(tanh, x);
  CHECK1(exp, x);
  CHECK1(exp2, x);
  CHECK1(expm1, x);
  CHECK1(ilogb, x);
  CHECK2(ldexp, x, power);
  CHECK1(log, x);
  CHECK1(log10, x);
  CHECK1(log1p, x);
  CHECK1(log2, x);
  CHECK1(logb, x);
  CHECK2(scalbn, x, power);
  CHECK2(scalbln, x, exponent);
  CHECK1(cbrt, x);
  CHECK1(abs, x);
  CHECK1(fabs, x);
  CHECK2(hypot, x, y);
  CHECK2(pow, x, y);
  CHECK1(sqrt, x);
  CHECK1(erf, x);
  CHECK1(erfc, x);
  CHECK1(lgamma, x);
  CHECK1(tgamma, x);
  CHECK1(ceil, x);
  CHECK1(floor, x);
  CHECK1(nearbyint, x);
  CHECK1(rint, x);
  CHECK1(lrint, x);
  CHECK1(llrint, x);
  CHECK1(round, x);
  CHECK1(lround, x);
  CHECK1(llround, x);
  CHECK1(trunc, x);
  CHECK2(fmod, x, y);
  CHECK2(remainder, x, y);
  CHECK2(copysign, x, y);
  CHECK2(nextafter, x, y);
  CHECK2(fdim, x, y);
  CHECK2(fmax, x, y);
  CHECK2(fmin, x, y);
  CHECK3(fma, x, y, z);
  CHECK3(lerp, x, y, z);
  CHECK1(fpclassify, x);
  CHECK1(isfinite, x);
  CHECK1(isinf, x);
  CHECK1(isnan, x);
  CHECK1(isnormal, x);
  CHECK1(signbit, x);
  CHECK2(isgreater, x, y);
  CHECK2(isgreaterequal, x, y);
  CHECK2(isless, x, y);
  CHECK2(islessequal, x, y);
  CHECK2(islessgreater, x, y);
  CHECK2(isunordered, x, y);
  CHECK3(assoc_laguerre, n, m, x);
  CHECK3(assoc_legendre, n, m, x);
  CHECK2(beta, x, y);
  CHECK1(comp_ellint_1, x);
  CHECK1(comp_ellint_2, x);
  CHECK2(comp_ellint_3, x, y);
  CHECK2(cyl_bessel_i, x, y);
  CHECK2(cyl_bessel_j, x, y);
  CHECK2(cyl_bessel_k, x, y);
  CHECK2(cyl_neumann, x, y);
  CHECK2(ellint_1, x, y);
  CHECK2(ellint_2, x, y);
  CHECK3(ellint_3, x, y, z);
  CHECK1(expint, x);
  CHECK2(hermite, n, x);
  CHECK2(laguerre, n, x);
  CHECK2(legendre, n, x);
  CHECK1(riemann_zeta, x);
  CHECK2(sph_bessel, n, x);
  CHECK3(sph_legendre, n, m, x);
  CHECK2(sph_neumann, n, x);
  CHECK3(hypot, x, y, z);

  Vec<int> powers, quotients;
  Vec<double> whole;
  auto f = std::frexp(x, &powers);
  auto g = std::modf(a, &whole);
  auto h = std::remquo(a, y, &quotients);
  for (int i = 0; i < 2; ++i) {
    int p = 0, t = 0;
    double w = 0;
    if (!same(f[i], std::frexp(x[i], &p)) || powers[i] != p ||
        !same(g[i], std::modf(a[i], &w)) || !same(whole[i], w) ||
        !same(h[i], std::remquo(a[i], y[i], &t)) || quotients[i] != t)
      return 2;
  }
  checks += 3;

  Vec<Complex> c(x, y), d(y, -z);
  CHECK1(real, c);
  CHECK1(imag, c);
  CHECK1(abs, c);
  CHECK1(arg, c);
  CHECK1(norm, c);
  CHECK1(conj, c);
  CHECK1(proj, c);
  CHECK1(exp, c);
  CHECK1(log, c);
  CHECK1(log10, c);
  CHECK1(sqrt, c);
  CHECK1(sin, c);
  CHECK1(asin, c);
  CHECK1(cos, c);
  CHECK1(acos, c);
  CHECK1(tan, c);
  CHECK1(atan, c);
  CHECK1(sinh, c);
  CHECK1(asinh, c);
  CHECK1(cosh, c);
  CHECK1(acosh, c);
  CHECK1(tanh, c);
  CHECK1(atanh, c);
  CHECK2(pow, c, d);
  CHECK2(polar, x, y);
  std::printf("%d SIMD math calls\n", checks);
  return checks == 116 ? 0 : 3;
}
