/* cf-test
purpose = "Preserve a mapped reference across ownership transfer."
clauses = ["map.cons","container.requirements.general"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <utility>
int main() {
  std::map<int, int> m{{1, 20}, {2, 22}};
  auto p = m.begin();
  auto a = std::move(m);
  std::map<int, int> b;
  b = std::move(a);
  return p == b.begin() ? p->second + b.rbegin()->second : 1;
}
