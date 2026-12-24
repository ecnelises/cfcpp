/* cf-test
purpose = "Subrank does not restrict list initialization between equal-rank floating types."
clauses = ["conv.rank", "dcl.init.list"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <stdfloat>
int main() {
  std::float32_t x = 0.1f32;
  float y{x};
  std::float32_t z{y};
  std::float64_t a{0.1};
  double b{a};
  std::float64_t c{b};
  std::float32_t d{0.1f};
  return z == x && c == a && d == x ? 42 : 1;
}
