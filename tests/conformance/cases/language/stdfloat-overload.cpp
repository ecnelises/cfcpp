/* cf-test
purpose = "Prefer conversions of equal floating rank after comparing promotions, including references and braced arguments."
clauses = ["over.ics.rank", "conv.fpprom", "conv.rank"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <stdfloat>
using F = std::float32_t;
using D = std::float64_t;
constexpr int select(F) { return 1; }
constexpr int select(D) { return 2; }
constexpr int select(long long) { return 3; }
constexpr int reverse(float) { return 5; }
constexpr int reverse(double) { return 7; }
constexpr int prefer_promotion(F) { return 0; }
constexpr int prefer_promotion(double) { return 11; }
constexpr int cref(const float &) { return 13; }
constexpr int cref(const double &) { return 0; }
static_assert(select(0.f) == 1 && select(0.) == 2);
static_assert(reverse(1.f32) == 5 && reverse(1.f64) == 7);
static_assert(prefer_promotion(0.f) == 11);
static_assert(cref(0.f32) == 13);
int main() {
  float x = 1;
  D y = 2;
  return select({x}) + select({1.}) + reverse(0.f32) + reverse(y) +
         prefer_promotion(x) + cref(0.f32) + 3;
}
