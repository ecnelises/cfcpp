/* cf-test
purpose = "Exclude constant evaluation of map construction before C++26."
clauses = ["map.cons","expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [20,23]
*/
#include <map>
constexpr int f() {
  std::map<int, int> m; // cf-fail
  return m.size();
}
static_assert(!f()); // cf-call
