/* cf-test
purpose = "Return mutable map iterators from key bounds."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> m{{1, 20}, {3, 22}};
  auto a = m.lower_bound(1), b = m.upper_bound(2);
  return a->second + b->second;
}
