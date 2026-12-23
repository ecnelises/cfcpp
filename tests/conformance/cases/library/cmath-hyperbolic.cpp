/* cf-test
purpose = "Retain finite hyperbolic values beyond the exponential overflow threshold."
clauses = ["cmath.syn", "c.math"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <limits>
#include <math.h>
int main() {
  double large = std::sinh(710.);
  if (!(large > 1.11e308 && large < 1.12e308) || std::cosh(-710.) != large)
    return 1;
  if (!std::signbit(sinhf(-0.f)) || !std::signbit(tanhl(-0.L)) ||
      !std::signbit(asinh(-0.)) || !std::signbit(atanhf(-0.f)))
    return 2;
  if (std::tanh(-HUGE_VAL) != -1 || std::atanh(-1.) != -HUGE_VAL ||
      !std::isnan(std::acosh(0.5)) || !std::isnan(std::atanh(1.5)))
    return 3;
  if (std::acosh(1.) != 0 || std::acosh(0x1.0000000000001p0) <= 2e-8 ||
      !std::isfinite(std::asinh(std::numeric_limits<double>::max())))
    return 4;
  if (std::sinh(0x1p-1000) != 0x1p-1000 || std::cosh(0x1p-500) != 1)
    return 5;
  return std::abs(std::atanh(std::tanh(0.75)) - 0.75) < 1e-15 ? 42 : 6;
}
