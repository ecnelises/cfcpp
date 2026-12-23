/* cf-test
purpose = "Return the insertion point twice for a missing key."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> s{20, 22};
  auto [p, q] = s.equal_range(21);
  return p == q && p != s.end() && s.find(21) == s.end() ? *p + *s.begin() : 1;
}
