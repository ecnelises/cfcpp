/* cf-test
purpose = "Pass extra query arguments and propagate throwing specifications"
clauses = ["exec.env"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
struct E {
  int query(int, int x) const { return x + 1; }
};
int main() {
  ex::env e{ex::env<>{}, E{}};
  static_assert(!noexcept(e.query(1, 2)));
  return e.query(0, 41);
}
