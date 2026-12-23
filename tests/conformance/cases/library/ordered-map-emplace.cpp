/* cf-test
purpose = "Construct a pair from separate key and mapped arguments."
clauses = ["map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> m;
  auto a = m.emplace(1, 42);
  return a.second ? a.first->second : 0;
}
