/* cf-test
purpose = "Move and order packed bits through proxy references."
clauses = ["stable.sort","vector.bool"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <vector>
int main() {
  std::vector<bool> v{1, 0, 1, 0};
  std::ranges::stable_sort(v);
  return !v[0] && !v[1] && v[2] && v[3] ? 42 : 1;
}
