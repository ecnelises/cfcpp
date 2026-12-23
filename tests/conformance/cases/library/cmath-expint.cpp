/* cf-test
purpose = "Keep exponential integrals finite near a zero and beyond the exponential range."
clauses = ["sf.cmath.expint"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
int main() {
  if (std::abs(std::expint(1) - 1.8951178163559368) > 1e-15)
    return 1;
  if (std::abs(std::expintl(-10) + 4.156968929685325e-6) > 1e-20)
    return 2;
  if (std::abs(std::expint(.3725074107813666)) > 1e-16)
    return 3;
  double high = std::expint(715.);
  return std::isfinite(high) && high > 1e307 && std::expintf(-1) < 0 ? 42 : 4;
}
