/* cf-test
purpose = "Construct and mutate complex values with imaginary literals and self-aliasing."
clauses = ["complex.members", "complex.member.ops", "complex.ops", "complex.literals"]
mode = "run"
result = 42
hosted = true
*/
#include <complex>
#include <type_traits>
using C = std::complex<double>;
using namespace std::complex_literals;
static_assert(std::is_trivially_copyable_v<C>);
static_assert(C(1, 2) * C(3, 4) == C(-5, 10));
static_assert(C(1, 2) / C(1, 2) == 1.);
static_assert(std::norm(C(3, 4)) == 25.);
static_assert(2.0 + 4i == C(2, 4));
static_assert(2.0f + 3if == std::complex<float>(2, 3));
int main() {
  C a(3, 4);
  a *= a;
  if (a != C(-7, 24))
    return 2;
  a /= C(3, 4);
  return a == C(3, 4) ? 42 : 1;
}
