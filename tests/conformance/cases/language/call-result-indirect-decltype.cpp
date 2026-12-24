/* cf-test
purpose = "Apply result adjustment while deducing decltype(auto)."
clauses = ["expr.call", "expr.type"]
mode = "run"
result = 42
*/
#include <type_traits>
const int f() { return 42; }
decltype(auto) g() {
  auto p = &f;
  return p();
}
static_assert(std::is_same_v<decltype(g), int()>);
int main() { return g(); }
