/* cf-test
purpose = "Find scalar, complex and vector calls with simd included before other overloads."
clauses = ["simd.math", "simd.complex.math", "simd.alg"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <algorithm>
#include <cmath>
#include <complex>
#include <simd>
namespace s = std::simd;
int main() {
  s::vec<double, 4> a(3.), b(4.);
  auto d = std::hypot(a, b);
  auto z = std::complex<double>(3, 4);
  if (std::abs(z) != 5. || std::max(1, 2) != 2 || std::max(a, b)[0] != 4.)
    return 1;
  if (std::atan2(a, b)[0] != std::atan2(3., 4.))
    return 2;
  return int(d[1] * 8 + std::sqrt(4.));
}
