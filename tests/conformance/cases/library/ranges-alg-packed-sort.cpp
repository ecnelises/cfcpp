/* cf-test
purpose = "Sort packed bits through writable proxy references."
clauses = ["sort","vector.bool"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <vector>
#include <type_traits>
#include <algorithm>
int main() {
  std::vector<bool> v{true, false, true, false};
  std::ranges::sort(v);
  return !v[0] && !v[1] && v[2] && v[3] ? 42 : 1;
}
