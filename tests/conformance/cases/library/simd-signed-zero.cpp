/* cf-test
purpose = "Return masks and distinct signed zeros for floating lanes and the principal complex square root."
clauses = ["simd.math", "simd.complex.math"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <complex>
#include <simd>
using V = std::simd::vec<double, 2>;
using C = std::simd::vec<std::complex<double>, 2>;
constexpr V zeros([](int i) { return i ? -0. : 0.; });
static_assert(std::signbit(zeros).to_ullong() == 2);
static_assert(std::signbit(std::sqrt(zeros)).to_ullong() == 2);
constexpr C x(V(-4.), zeros);
constexpr auto roots = std::sqrt(x);
static_assert(roots[0].imag() == 2. && roots[1].imag() == -2.);
int main() {
  return std::signbit(std::copysign(V(2.), zeros)).to_ullong() == 2 ? 42 : 1;
}
