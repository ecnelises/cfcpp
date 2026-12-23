/* cf-test
purpose = "Avoid an overflowing difference between opposite finite endpoints."
clauses = ["c.math.lerp", "c.math.hypot3"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
constexpr double big = 0x1.fffffffffffffp+1023;
static_assert(std::lerp(-big, big, 0.5) == 0.0);
static_assert(std::lerp(12., 17., 1.) == 17.);
static_assert(std::is_same_v<decltype(std::lerp(1.f, 2.f, 3.f)), float>);
static_assert(std::is_same_v<decltype(std::hypot(1, 2.f, 3.f)), double>);
int main() {
  if (std::hypot(3e200, 4e200) / 1e200 < 4.99 || !std::isfinite(std::hypot(3e200, 4e200)))
    return 1;
  return std::hypot(2., 3., 6.) == 7 ? 42 : 2;
}
