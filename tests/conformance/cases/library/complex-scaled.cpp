/* cf-test
purpose = "Keep representable cross terms in products and quotients across the binary64 range."
clauses = ["complex.member.ops", "complex.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <complex>
using C = std::complex<double>;
constexpr double a = 0x1p1000, b = 0x1p-1000;
static_assert(C(a, a) / C(a, a) == 1.);
static_assert(C(b, b) / C(b, -b) == C(0, 1));
static_assert(C(a, b) * C(b, b) == C(1, 1));
int main() {
  C p = C(a, b) * C(a, b);
  if (!std::isinf(p.real()) || p.imag() != 2)
    return 1;
  C q = C(a, a) / C(b, b);
  if (!std::isinf(q.real()) || q.imag() != 0)
    return 2;
  C r = C(1, -1) / C(a, -a);
  return r == b ? 42 : 3;
}
