/* cf-test
purpose = "Apply scalar overloads, projection and polar construction through the compatibility header."
clauses = ["complex.value.ops", "cmplx.over"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <complex.h>
#include <type_traits>
using namespace std::literals;
static_assert(std::norm(3) == 9.);
static_assert(std::is_same_v<decltype(std::conj(2)), std::complex<double>>);
static_assert(std::real(2.0 + 3i) == 2);
static_assert(std::abs(3. + 4i) == 5);
static_assert(std::proj(1. + 2i) == 1. + 2i);
int main() {
  auto v = std::polar(2., 0.);
  return std::real(v) + std::imag(v) + 40;
}
