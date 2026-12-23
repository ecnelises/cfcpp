/* cf-test
purpose = "Write through bit proxies as an output iterator."
clauses = ["alg.copy","vector.bool"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <vector>
#include <type_traits>
#include <algorithm>
#include <ranges>
int main() {
  std::vector<bool> v(3);
  bool x[] = {true, false, true};
  auto r = std::ranges::copy(x, v.begin());
  static_assert(std::ranges::output_range<std::vector<bool>, bool>);
  return r.out == v.end() && v[0] && !v[1] && v[2] ? 42 : 1;
}
