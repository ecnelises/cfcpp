/* cf-test
purpose = "Check the critical strip, reflection, trivial zeros and both sides of the pole."
clauses = ["sf.cmath.riemann.zeta"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <numbers>
int main() {
  if (std::riemann_zetaf(0) != -.5f || std::riemann_zeta(-254) != 0)
    return 1;
  if (std::abs(std::riemann_zetal(-1) + 1.L / 12) > 1e-16)
    return 2;
  double pi = std::numbers::pi;
  if (std::abs(std::riemann_zeta(2) - pi * pi / 6) > 1e-15 ||
      std::abs(std::riemann_zeta(.5) + 1.4603545088095868) > 1e-15)
    return 3;
  if (std::riemann_zeta(0x1.fffffffffffffp-1) >= 0 ||
      std::riemann_zeta(0x1.0000000000001p0) <= 0)
    return 4;
  return 42;
}
