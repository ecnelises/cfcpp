/* cf-test
purpose = "Retain the previous mapping after braced duplicate insertion."
clauses = ["unord.map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
int main() {
  std::unordered_map<int, int> m{{1, 20}, {2, 22}};
  auto p = m.insert({1, 1});
  return !p.second ? p.first->second + m[2] : 1;
}
