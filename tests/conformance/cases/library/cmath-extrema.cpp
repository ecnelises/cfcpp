/* cf-test
purpose = "Distinguish NaN propagation from selection of a numeric extremum in C++26."
clauses = ["cmath.syn"]
years = [26]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <math.h>
#include <type_traits>
static_assert(std::is_same_v<decltype(std::fminimum(1.f, 2.f)), float>);
static_assert(std::is_same_v<decltype(std::fmaximum(1.f, 2)), double>);
static_assert(std::signbit(std::fminimum(-0., 0.)));
static_assert(std::signbit(std::fminimum_num(0., -0.)));
static_assert(!std::signbit(std::fmaximum(0., -0.)));
static_assert(!std::signbit(std::fmaximum_num(-0., 0.)));
int main() {
  if (!std::isnan(std::fminimum(1., NAN)) || !std::isnan(fmaximum(NAN, 2.)))
    return 1;
  if (fminimum_num(3., NAN) != 3. || std::fmaximum_num(NAN, 4.) != 4.)
    return 2;
  if (!std::isnan(std::fmaximum_num(NAN, NAN)))
    return 3;
  return std::fminimum(42, 100.L) == std::fmaximum(41, 42) ? 42 : 4;
}
