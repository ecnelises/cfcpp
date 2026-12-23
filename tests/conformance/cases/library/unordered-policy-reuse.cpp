/* cf-test
purpose = "Reuse an empty map and diagnose a missing key through checked access."
clauses = ["unord.map.elem"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
#include <stdexcept>
int main() {
  std::unordered_map<int, int> m{{1, 2}, {3, 4}};
  m.clear();
  m[1] = 42;
  try {
    m.at(3);
    return 1;
  } catch (const std::out_of_range &) {
  }
  return m.at(1);
}
