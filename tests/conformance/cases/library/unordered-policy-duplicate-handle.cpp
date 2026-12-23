/* cf-test
purpose = "Return a handle that retains the rejected mapping."
clauses = ["unord.req","container.node.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
#include <utility>
int main() {
  std::unordered_map<int, int> m{{1, 20}}, n{{1, 22}};
  auto h = m.extract(1);
  auto r = n.insert(std::move(h));
  return !r.inserted && r.node ? r.node.mapped() + r.position->second : 0;
}
