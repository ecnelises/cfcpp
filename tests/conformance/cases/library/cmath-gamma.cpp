/* cf-test
purpose = "Apply recurrence and reflection away from and next to gamma poles."
clauses = ["cmath.syn", "c.math"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <numbers>
#include <math.h>
int main() {
  if (std::tgamma(6) != 120 || std::lgamma(1.) != 0 || lgammaf(2.f) != 0)
    return 1;
  double half = std::sqrt(std::numbers::pi);
  if (std::abs(std::tgamma(0.5) - half) > 1e-15 ||
      std::abs(tgammal(-0.5L) + 2 * half) > 1e-15)
    return 2;
  double below = std::nextafter(-17., -18.);
  double above = std::nextafter(-17., -16.);
  if (!(std::tgamma(below) > 0 && std::tgamma(above) < 0))
    return 3;
  if (std::abs(std::lgamma(above) + 0.23400878325950386) > 2e-16)
    return 4;
  if (std::tgamma(-0.) != -HUGE_VAL || !std::isnan(std::tgamma(-2.)) ||
      !std::isinf(std::lgamma(-3.)))
    return 5;
  return std::isfinite(std::tgamma(171.5)) && std::isinf(std::tgamma(172.)) ? 42 : 6;
}
