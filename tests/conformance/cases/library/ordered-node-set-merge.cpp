/* cf-test
purpose = "Leave duplicate keys in the source of a unique merge."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::multiset<int> m{20, 22, 22};
  std::set<int> s{20};
  s.merge(m);
  return m.size() == 2 && s.size() == 2 ? *s.begin() + *s.rbegin() : 1;
}
