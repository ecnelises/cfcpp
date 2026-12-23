/* cf-test
purpose = "Convert character strings into owned map keys."
clauses = ["map.access","map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <string>
int main() {
  std::map<std::string, int> m;
  m["abc"] = 22;
  m.try_emplace("def", 20);
  return m.at("abc") + m.at("def");
}
