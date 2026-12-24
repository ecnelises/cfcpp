/* cf-test
purpose = "Invoke the complex overloads through std with component, power and polar results."
clauses = ["simd.complex.math"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <complex>
#include <simd>
namespace s = std::simd;
using V = s::vec<double, 3>;
using Z = s::vec<std::complex<double>, 3>;
using C = Z::value_type;
constexpr Z z(V(3.), V(4.));
static_assert(std::norm(z)[0] == 25);
static_assert(std::abs(z)[1] == 5);
static_assert(std::conj(z)[2] == C(3., -4.));
static_assert(std::real(z)[2] == 3.);
static_assert(std::imag(z)[1] == 4.);
static_assert(std::pow(z, Z(C(2.)))[0] == C(-7., 24.));
static_assert(std::sqrt(z)[1] == C(2., 1.));
int main() {
  auto a = std::polar(V(42.));
  return a[0] == C(42., 0.) ? 42 : 1;
}
