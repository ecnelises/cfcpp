/* cf-test
purpose = "Insert a list of key and mapped value pairs."
clauses = ["map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> m;
  m.insert({{1, 20}, {2, 22}});
  return m.at(1) + m.at(2);
}
