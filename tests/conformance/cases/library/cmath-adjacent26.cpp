/* cf-test
purpose = "Step up and down across signed zero and finite boundaries in C++26."
clauses = ["cmath.syn"]
years = [26]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <limits>
#include <math.h>
#include <type_traits>
static_assert(std::is_same_v<decltype(std::nextup(1)), double>);
static_assert(std::nextup(-0.) == 0x1p-1074);
static_assert(std::nextdown(0.f) == -0x1p-149f);
static_assert(std::signbit(std::nextup(-0x1p-1074)));
static_assert(!std::signbit(std::nextdown(0x1p-1074)));
static_assert(std::nextup(1.) == 0x1.0000000000001p0);
static_assert(std::nextdown(-1.) == -0x1.0000000000001p0);
int main() {
  if (nextupf(-HUGE_VALF) != std::numeric_limits<float>::lowest() ||
      nextdown(HUGE_VAL) != std::numeric_limits<double>::max())
    return 1;
  if (!std::isinf(nextupl(HUGE_VALL)) || !std::isnan(nextdownf(NAN)))
    return 2;
  return std::nextdown(std::nextup(42.)) == 42 ? 42 : 3;
}
