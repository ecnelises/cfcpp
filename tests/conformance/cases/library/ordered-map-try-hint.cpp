/* cf-test
purpose = "Return the original iterator after hinted duplicate insertion."
clauses = ["map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> m;
  auto p = m.try_emplace(m.begin(), 1, 42);
  auto r = m.try_emplace(p, 1, 99);
  return p == r ? r->second : 1;
}
