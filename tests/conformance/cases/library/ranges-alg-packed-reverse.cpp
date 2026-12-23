/* cf-test
purpose = "Reverse writable packed bits through the iterator CPO."
clauses = ["alg.reverse","vector.bool"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <vector>
#include <type_traits>
#include <algorithm>
int main() {
  std::vector<bool> v{1, 0, 0};
  std::ranges::reverse(v);
  return !v[0] && !v[1] && v[2] ? 42 : 1;
}
