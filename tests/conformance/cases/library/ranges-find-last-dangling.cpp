/* cf-test
purpose = "Return dangling for the suffix of a temporary vector."
clauses = ["alg.find.last"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <algorithm>
#include <type_traits>
#include <utility>
#include <vector>
int main() {
  auto result = std::ranges::find_last(std::vector<int>{42}, 42);
  static_assert(std::is_same_v<decltype(result), std::ranges::dangling>);
  return 42;
}
