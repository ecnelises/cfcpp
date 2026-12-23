/* cf-test
purpose = "Insert a braced value and a converting pair."
clauses = ["map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <utility>
int main() {
  std::map<int, int> m;
  auto a = m.insert({1, 20});
  auto b = m.insert(std::pair{2, 22});
  return a.second && b.second ? a.first->second + b.first->second : 0;
}
