/* cf-test
purpose = "Distinguish argument-domain failures, NaN inputs and limiting values."
clauses = ["sf.cmath", "sf.cmath.beta", "sf.cmath.expint", "sf.cmath.riemann.zeta"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <cerrno>
int main() {
  errno = 0;
  if (!std::isnan(std::beta(-1., NAN)) || errno)
    return 1;
  if (!std::isnan(std::beta(0, 3)) || errno != EDOM)
    return 2;
  if (std::expint(-INFINITY) != 0 || !std::signbit(std::expint(-INFINITY)))
    return 3;
  return std::riemann_zeta(INFINITY) == 1 ? 42 : 4;
}
