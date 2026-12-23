/* cf-test
purpose = "Insert a range of pairs with unqualified keys."
clauses = ["map.modifiers"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <map>
#include <utility>
int main() {
  std::pair<int, int> a[] = {{1, 20}, {2, 22}};
  std::map<int, int> m;
  m.insert_range(a);
  return m.at(1) + m.at(2);
}
