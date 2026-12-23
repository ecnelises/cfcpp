/* cf-test
purpose = "Use the near edge of an equivalent group far from the hint."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <iterator>
int main() {
  std::multimap<int, int> m{{1, 9}, {2, 5}, {3, 2}, {4, 22}, {4, 10}};
  auto r = m.emplace_hint(m.begin(), 4, 20);
  return r == m.lower_bound(4) ? r->second + std::next(r)->second : 0;
}
