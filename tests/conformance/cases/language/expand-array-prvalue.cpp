/* cf-test
purpose = "Keep a runtime initializer out of the distance calculation"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
constexpr int f(int a) {
  int n = 0;
  template for (auto x : std::array{a, 22}) { n += x; }
  return n;
}
static_assert(f(20) == 42);
int main() { return f(20); }
