/* cf-test
purpose = "Constrain floating broadcasts by exact representability and permit values converted to complex components."
clauses = ["simd.ctor", "simd.general"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <complex>
#include <simd>
namespace s = std::simd;
using F = s::vec<float, 2>;
using C = s::vec<std::complex<float>, 2>;
static_assert(!std::is_convertible_v<int, F>);
static_assert(std::is_convertible_v<decltype(std::cw<16777216>), F>);
static_assert(!std::is_convertible_v<decltype(std::cw<16777217>), F>);
static_assert(
    !std::is_convertible_v<decltype(std::cw<-1>), s::vec<unsigned, 2>>);
constexpr F a(std::cw<42>);
constexpr C c(std::cw<42>);
static_assert(a[1] == 42.f && c[1].real() == 42.f && c[1].imag() == 0.f);
int main() { return int(c[0].real()); }
