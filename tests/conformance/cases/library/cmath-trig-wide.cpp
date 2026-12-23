/* cf-test
purpose = "Reduce large binary64 angles and preserve small remainders near quadrants."
clauses = ["cmath.syn", "c.math"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <limits>
#include <numbers>
bool close(double got, double want) {
  return std::abs(got - want) <= 5e-16 * std::abs(want);
}
int main() {
  double big = std::numeric_limits<double>::max();
  if (!close(std::sin(big), 0x1.452fc98b34e97p-8) ||
      !close(std::cos(-big), -0x1.fffe62ecfab75p-1) ||
      !close(std::tan(big), -0x1.4530cfe729484p-8))
    return 1;
  if (!close(std::cos(std::numbers::pi / 2), 0x1.1a62633145c07p-54))
    return 2;
  if (!close(std::tan(0x1.00002ce052f84p+19), -0x1.813ca56c2df72p+35))
    return 3;
  if (!close(std::sin(0x1.fffffffffffffp+18), 0x1.57481ec7171cap-3) ||
      !close(std::sin(0x1p19), 0x1.57481ec90fde3p-3))
    return 4;
  return close(std::sin(-1e300), 0x1.a2c16b010e385p-1) ? 42 : 5;
}
