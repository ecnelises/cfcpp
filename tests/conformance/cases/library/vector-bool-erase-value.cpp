/* cf-test
purpose = "Compact remaining proxy elements when erasing a bit value."
clauses = ["vector.bool","vector.erasure"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
int main() {
  std::vector<bool> v{1, 0, 1, 0, 1};
  auto n = std::erase(v, true);
  return n == 3 && v.size() == 2 && !v[0] && !v[1] ? 42 : 1;
}
