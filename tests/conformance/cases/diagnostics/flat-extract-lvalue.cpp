/* cf-test
purpose = "Require an rvalue to extract both columns."
clauses = ["flat.map.modifiers"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
*/
#include <flat_map>
int main() {
  std::flat_map<int, int> m;
  auto columns = m.extract(); // cf-fail
}
