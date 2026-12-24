/* cf-test
purpose = "Rank final conversions in both directions only after the implicit object sequences tie."
clauses = ["over.ics.rank", "over.match.conv", "over.match.best.general"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <stdfloat>
using F = std::float32_t;
using D = std::float64_t;
struct Both {
  constexpr operator F() const { return 11.F32; }
  constexpr operator D() const { return 13.F64; }
  constexpr operator int() const { return -1; }
};
struct Mutable {
  constexpr operator float() const { return 0; }
  constexpr operator double() { return 17.; }
};
struct Single {
  constexpr operator F() const { return 1.F32; }
};
constexpr int f(float) { return 1; }
constexpr int f(double) { return 0; }
int main() {
  float x = Both{};
  double y = Both{};
  Mutable m;
  float z = m;
  return int(x + y + z) + f(Single{});
}
