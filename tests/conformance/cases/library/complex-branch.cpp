/* cf-test
purpose = "Follow the signs of zero on the square root, logarithm and inverse function cuts."
clauses = ["complex.transcendentals", "complex.value.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <complex>
#include <numbers>
using C = std::complex<double>;
int main() {
  C upper(-4, 0.), lower(-4, -0.);
  if (std::sqrt(upper) != C(0, 2) || std::sqrt(lower) != C(0, -2))
    return 1;
  if (std::arg(upper) != std::numbers::pi ||
      std::log(lower).imag() != -std::numbers::pi)
    return 2;
  if (!(std::acos(lower).imag() > 0 && std::asin(lower).imag() < 0))
    return 3;
  if (std::acosh(upper).imag() != std::numbers::pi)
    return 4;
  C v = std::atanh(C(1, -0.));
  return std::isinf(v.real()) && std::signbit(v.imag()) ? 42 : 5;
}
