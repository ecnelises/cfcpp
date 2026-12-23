/* cf-test
purpose = "Read an existing mapped value through a const map."
clauses = ["map.access"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> m{{1, 42}};
  const auto &c = m;
  return c.at(1);
}
