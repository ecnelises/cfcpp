/* cf-test
purpose = "Construct complex vectors from component vectors and update real and imaginary parts independently."
clauses = ["simd.ctor", "simd.complex.access", "simd.binary", "simd.comparison"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <complex>
#include <simd>
namespace s = std::simd;
using C = std::complex<float>;
using Z = s::vec<C, 3>;
using V = s::vec<float, 3>;
constexpr V a(2.f);
constexpr Z z(a, V(3.f));
static_assert(z[0] == C(2, 3));
static_assert(z.real()[1] == 2);
static_assert(z.imag()[2] == 3);
constexpr auto q = z * z;
static_assert(q[1] == C(-5, 12));
static_assert(s::all_of(z == z));
int main() {
  Z v = z;
  v.real(V(3.f));
  v.imag(V(1.f));
  return int(v[2].imag() + v[1].real()) + 38;
}
