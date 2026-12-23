/* cf-test
purpose = "Copy mapped objects into independent storage."
clauses = ["unord.map.cnstr"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
int main() {
  std::unordered_map<int, int> m{{1, 20}, {2, 22}};
  auto n = m;
  m.erase(1);
  return n.at(1) + n.at(2);
}
