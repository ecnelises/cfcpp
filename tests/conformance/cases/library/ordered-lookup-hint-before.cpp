/* cf-test
purpose = "Place a hinted equivalent key close to the start of its group."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <iterator>
int main() {
  std::multimap<int, int> m{{1, 9}, {2, 22}, {2, 7}, {4, 50}};
  auto r = m.emplace_hint(m.begin(), 2, 20);
  return r == m.lower_bound(2) && std::next(r)->second == 22
             ? r->second + std::next(r)->second
             : 0;
}
