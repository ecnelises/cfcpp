/* cf-test
purpose = "Resolve a hinted braced insertion against iterator overloads."
clauses = ["map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <utility>
int main() {
  std::map<int, int> m;
  auto p = m.insert(m.end(), std::pair{1, 20});
  auto q = m.insert(m.begin(), {2, 22});
  return p->second + q->second;
}
