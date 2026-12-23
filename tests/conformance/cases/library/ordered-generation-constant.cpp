/* cf-test
purpose = "Convert a mutable iterator reached from the end of the restored map."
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
  m.insert(std::move(h));
  auto p = m.end();
  --p;
  std::map<int, int>::const_iterator q = p;
  return q->second + m.at(1);
}
