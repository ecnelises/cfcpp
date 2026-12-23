/* cf-test
purpose = "Insert at the end of an equivalent range by default."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <iterator>
int main() {
  std::multimap<int, int> m;
  m.emplace(1, 20);
  m.emplace(3, 9);
  m.emplace(1, 22);
  auto [p, q] = m.equal_range(1);
  return p->second == 20 && q->first == 3 ? p->second + std::next(p)->second
                                          : 0;
}
