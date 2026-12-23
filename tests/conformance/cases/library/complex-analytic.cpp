/* cf-test
purpose = "Recover the original value through local inverses away from branch cuts."
clauses = ["complex.transcendentals"]
mode = "run"
result = 42
hosted = true
*/
#include <complex>
using C = std::complex<double>;
int main() {
  C z(0.25, -0.5);
  if (std::abs(std::exp(std::log(z)) - z) > 1e-14 ||
      std::abs(std::sin(std::asin(z)) - z) > 1e-14 ||
      std::abs(std::cos(std::acos(z)) - z) > 1e-14 ||
      std::abs(std::tan(std::atan(z)) - z) > 1e-14)
    return 1;
  if (std::abs(std::sinh(std::asinh(z)) - z) > 1e-14 ||
      std::abs(std::cosh(std::acosh(z)) - z) > 1e-14 ||
      std::abs(std::tanh(std::atanh(z)) - z) > 1e-14)
    return 2;
  return std::abs(std::log10(C(100)) - 2.) < 1e-14 ? 42 : 3;
}
