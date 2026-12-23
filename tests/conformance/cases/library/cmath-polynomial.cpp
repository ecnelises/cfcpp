/* cf-test
purpose = "Evaluate Hermite and Laguerre polynomials with distinct degree and order."
clauses = ["sf.cmath.hermite", "sf.cmath.laguerre", "sf.cmath.assoc.laguerre"]
mode = "run"
result = 42
hosted = true
*/
#include <math.h>
#include <type_traits>
static_assert(std::is_same_v<decltype(std::laguerre(1, 2)), double>);
static_assert(std::is_same_v<decltype(hermite(1, 2.f)), float>);
static_assert(std::is_same_v<decltype(assoc_laguerrel(2, 1, 2)), long double>);
int main() {
  if (std::hermite(5, .5) != 41 || hermitef(3, -.5f) != 5)
    return 1;
  if (std::laguerre(2, 0.5) != 0.125 || laguerrel(2, 2) != -1)
    return 2;
  if (std::assoc_laguerre(2, 2, 0.5) != 4.125 || assoc_laguerref(4, 3, 0) != 35)
    return 3;
  return 42;
}
