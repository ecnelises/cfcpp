/* cf-test
purpose = "Place an equivalent key at the end of its group for end hints."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <iterator>
int main() {
  std::multimap<int, int> m{{1, 2}, {2, 20}, {4, 9}};
  auto p = m.emplace_hint(m.end(), 2, 22);
  return p == std::prev(m.upper_bound(2)) ? p->second + std::prev(p)->second
                                          : 0;
}
