/* cf-test
purpose = "Merge differently ordered sets without moving stored values."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <functional>
#include <utility>
int main() {
  std::set<int, std::greater<int>> a{22, 20};
  std::multiset<int> s;
  auto p = a.begin();
  s.merge(std::move(a));
  return a.empty() && &*p == &*s.rbegin() ? *s.begin() + *p : 1;
}
