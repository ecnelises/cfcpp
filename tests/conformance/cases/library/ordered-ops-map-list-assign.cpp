/* cf-test
purpose = "Replace contents from a list of key and value pairs."
clauses = ["map.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> m{{2, 2}};
  m = {{2, 22}, {1, 20}};
  return m.at(1) + m.at(2);
}
