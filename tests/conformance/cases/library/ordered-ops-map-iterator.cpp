/* cf-test
purpose = "Insert an iterator range of converting pairs."
clauses = ["map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <utility>
int main() {
  std::pair<int, int> a[] = {{1, 20}, {2, 22}};
  std::map<int, int> m;
  m.insert(a, a + 2);
  return m.at(1) + m.at(2);
}
