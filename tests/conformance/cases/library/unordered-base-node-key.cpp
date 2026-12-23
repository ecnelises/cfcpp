/* cf-test
purpose = "Recompute the bucket after modifying the key of a detached node."
clauses = ["container.node.observers","unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
#include <utility>
int main() {
  std::unordered_map<int, int> m{{1, 42}};
  auto p = m.extract(1);
  p.key() = 2;
  auto r = m.insert(std::move(p));
  return r.inserted ? m.at(2) : 1;
}
