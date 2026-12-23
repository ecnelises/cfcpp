/* cf-test
purpose = "Check half-order cylindrical Bessel and Neumann values and their Wronskian."
clauses = ["sf.cmath.cyl.bessel.j", "sf.cmath.cyl.neumann"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <numbers>
#include <type_traits>
static_assert(std::is_same_v<decltype(std::cyl_bessel_j(1, .5f)), double>);
static_assert(std::is_same_v<decltype(std::cyl_neumann(1.f, .5L)), long double>);
int main() {
  double x = 3.;
  double factor = std::sqrt(2 / (x * std::numbers::pi));
  if (std::abs(std::cyl_bessel_j(.5, x) - factor * std::sin(x)) > 1e-15 ||
      std::abs(std::cyl_neumann(.5, x) + factor * std::cos(x)) > 1e-15)
    return 1;
  x = 32.;
  double w = std::cyl_bessel_j(4, x) * std::cyl_neumann(3, x)
           - std::cyl_bessel_j(3, x) * std::cyl_neumann(4, x);
  return std::abs(w - 2 / (x * std::numbers::pi)) < 1e-15 ? 42 : 2;
}
