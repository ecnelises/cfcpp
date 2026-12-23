/* cf-test
purpose = "Mix component precisions in compound assignment and arithmetic in both orders."
clauses = ["complex.member.ops", "complex.value.ops", "complex.ops", "complex.literals"]
mode = "run"
result = 42
hosted = true
*/
#include <complex>
using namespace std::literals;
using C = std::complex<double>;
constexpr C calc() {
  C z = 4.0if;
  z += 1.0il;
  z *= 2if;
  z -= C(2, 3);
  z /= std::complex<float>(3, 0);
  return z;
}
static_assert(calc() == C(-4, -1));
static_assert(1.0 / 1i == -1i);
static_assert(3.0 - 4i == std::conj(3.0 + 4i));
static_assert(+1.5i * 2.0 == 3i);
int main() {
  C z;
  z = 3if;
  z.real(6);
  z.imag(z.real() + 1);
  return int(z.real() * z.imag());
}
