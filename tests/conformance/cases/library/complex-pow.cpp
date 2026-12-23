/* cf-test
purpose = "Use the three homogeneous power overloads and powers of an imaginary unit."
clauses = ["complex.transcendentals"]
mode = "run"
result = 42
hosted = true
*/
#include <complex>
using C = std::complex<double>;
int main() {
  C z(0, 1);
  if (std::pow<double>(z, 2.) != -1. || std::pow(2., C(3)) != 8.)
    return 1;
  return std::pow(z, C(5)) == z ? 42 : 2;
}
