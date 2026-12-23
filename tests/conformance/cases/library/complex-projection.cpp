/* cf-test
purpose = "Preserve signed zeros and project values with infinite components."
clauses = ["complex.value.ops", "complex.transcendentals"]
mode = "run"
result = 42
hosted = true
*/
#include <complex>
#include <limits>
using C = std::complex<double>;
int main() {
  double inf = std::numeric_limits<double>::infinity();
  C z = std::proj(C(-inf, -3));
  if (z.real() != inf || z.imag() != 0 || !std::signbit(z.imag()))
    return 1;
  C w = std::sqrt(C(-inf, -1));
  if (w.real() != 0 || w.imag() != -inf)
    return 2;
  C v = std::exp(C(-inf, -0.25));
  return v == 0. && std::signbit(v.imag()) ? 42 : 3;
}
