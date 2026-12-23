/* cf-test
purpose = "Traverse a const mapped interval with structured bindings."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  const std::map<int, int> m{{1, 20}, {2, 22}};
  auto [p, q] = m.equal_range(1);
  return m.contains(1) && m.count(2) == 1 ? p->second + q->second : 1;
}
