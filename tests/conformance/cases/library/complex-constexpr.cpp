/* cf-test
purpose = "Evaluate complex functions and promoted mixed powers at compile time in C++26."
clauses = ["complex.transcendentals", "complex.syn", "cmplx.over"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <complex>
#include <type_traits>
#include <version>
using C = std::complex<double>;
using namespace std::complex_literals;
static_assert(__cpp_lib_complex_udls == 201309L);
static_assert(__cpp_lib_constexpr_complex >= 202306L);
static_assert(std::sqrt(C(3, 4)) == C(2, 1));
static_assert(std::exp(C()) == C(1, 0));
static_assert(std::pow(1i, 2) == -1.);
static_assert(std::pow(1i, -1) == -1i);
static_assert(std::is_same_v<decltype(std::pow(2if, 2)), C>);
static_assert(
    std::is_same_v<decltype(std::pow(2.f, 2il)), std::complex<long double>>);
static_assert(std::is_same_v<decltype(std::pow(2if, 2i)), C>);
static_assert(std::abs(std::asinh(std::sinh(0.4i)) - 0.4i) < 1e-14);
int main() {
  return std::abs(std::pow(C(1, 2), C(1, 2)) -
                  C(-0.22251715680177267, 0.10070913113607541)) < 1e-14
             ? 42
             : 1;
}
