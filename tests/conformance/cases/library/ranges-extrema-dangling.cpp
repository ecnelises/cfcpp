/* cf-test
purpose = "Return two dangling fields for a temporary owning range."
clauses = ["alg.min.max"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <vector>
int main() {
  auto x = std::ranges::minmax_element(std::vector<int>{2, 40});
  static_assert(std::is_same_v<decltype(x.max), std::ranges::dangling>);
  return 42;
}
