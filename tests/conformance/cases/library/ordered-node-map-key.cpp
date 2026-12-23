/* cf-test
purpose = "Change the key and mapped value of an extracted node."
clauses = ["container.node.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <utility>
int main() {
  std::map<int, int> m{{1, 20}};
  auto h = m.extract(m.begin());
  h.key() = 2;
  h.mapped() += 22;
  auto r = m.insert(std::move(h));
  return r.inserted && r.position->first == 2 ? m.at(2) : 1;
}
