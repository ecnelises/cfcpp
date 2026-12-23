/* cf-test
purpose = "Return dangling when a found subrange would outlive its storage."
clauses = ["equal.range"]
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
  auto x = std::ranges::equal_range(std::vector<int>{40, 2}, 40,
                                    std::ranges::greater{});
  static_assert(std::is_same_v<decltype(x), std::ranges::dangling>);
  return 42;
}
