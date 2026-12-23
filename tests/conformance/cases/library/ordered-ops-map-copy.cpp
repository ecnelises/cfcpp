/* cf-test
purpose = "Deep copy keys and mapped values in both copy operations."
clauses = ["map.cons","container.requirements.general"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> m{{1, 20}, {2, 22}};
  auto a = m;
  a[1] = 9;
  std::map<int, int> b;
  b = m;
  m.erase(2);
  return b.at(1) + b.at(2);
}
