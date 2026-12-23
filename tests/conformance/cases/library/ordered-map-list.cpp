/* cf-test
purpose = "Build a map from braced key and value pairs."
clauses = ["map.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> m{{1, 20}, {2, 22}};
  return m.find(1)->second + m.find(2)->second;
}
