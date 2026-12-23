/* cf-test
purpose = "Erase by const and mutable iterators and follow their successors."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> m{{1, 6}, {3, 20}, {2, 1}, {4, 22}};
  auto p = m.erase(m.cbegin());
  auto q = m.erase(p);
  return q == m.begin() ? q->second + m.rbegin()->second : 1;
}
