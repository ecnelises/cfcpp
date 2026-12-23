/* cf-test
purpose = "Preserve the successor of a removed internal tree node."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> s{20, 1, 3, 22};
  auto q = s.find(20);
  auto p = s.erase(s.find(3));
  return q == p && s.erase(3) == 0 && s.erase(1) == 1 ? *p + *s.rbegin() : 1;
}
