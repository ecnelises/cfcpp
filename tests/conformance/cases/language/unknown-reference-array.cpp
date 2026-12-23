/* cf-test
purpose = "Inspect the static capacity of an array parameter."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
hosted = true
*/
#include <array>
int f(const std::array<int, 2> &r) {
  static_assert(r.size() == 2);
  return r[0] + r[1];
}
int main() {
  std::array<int, 2> a{40, 2};
  return f(a);
}
