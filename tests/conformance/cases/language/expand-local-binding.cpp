/* cf-test
purpose = "A constant reference can designate a runtime array element"
clauses = ["stmt.expand", "expr.const.init"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
constexpr int f(int a) {
  std::array<int, 3> xs{10, a, 10};
  int n = 0;
  template for (constexpr auto &x : xs) { n += x; }
  return n;
}
static_assert(f(22) == 42);
int main() { return f(22); }
