/* cf-test
purpose = "Insert immediately before a hint within an equivalent group."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <iterator>
int main() {
  std::multimap<int, int> m{{1, 20}, {1, 9}, {2, 1}};
  auto hint = std::next(m.begin());
  auto p = m.emplace_hint(hint, 1, 22);
  return std::next(p) == hint ? p->second + std::prev(p)->second : 0;
}
