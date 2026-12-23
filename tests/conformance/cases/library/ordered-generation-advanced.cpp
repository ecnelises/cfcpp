/* cf-test
purpose = "Reach a reinserted mapped node by increment and then go backwards."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <utility>
int main() {
  std::map<int, int> m{{1, 20}, {2, 22}};
  auto h = m.extract(2);
  auto r = m.insert(std::move(h));
  auto p = m.begin();
  ++p;
  auto a = p->second;
  --p;
  return a + p->second;
}
