/* cf-test
purpose = "Exclude constant evaluation of set construction before C++26."
clauses = ["set.cons","expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [20,23]
*/
#include <set>
constexpr int f() {
  std::set<int> s; // cf-fail
  return s.size();
}
static_assert(!f()); // cf-call
