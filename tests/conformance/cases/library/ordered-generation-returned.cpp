/* cf-test
purpose = "Use an iterator returned by insertion of a detached node."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <utility>
int main() {
  std::multiset<int> s{20, 22};
  auto h = s.extract(20);
  auto p = s.insert(std::move(h));
  auto q = p;
  ++q;
  return *p + *q;
}
