/* cf-test
purpose = "Exclude detached map key access in constant evaluation under N5050."
clauses = ["container.node.observers","expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <map>
constexpr int f() {
  std::map<int, int> m{{1, 42}};
  auto h = m.extract(1);
  return h.key(); // cf-fail
}
static_assert(f() == 1); // cf-call
