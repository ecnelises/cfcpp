/* cf-test
purpose = "Preserve an existing value on duplicate try_emplace."
clauses = ["map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> m;
  auto p = m.try_emplace(1, 42);
  auto q = m.try_emplace(1, 2);
  return p.second && !q.second && p.first == q.first ? q.first->second : 1;
}
