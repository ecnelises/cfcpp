/* cf-test
purpose = "The range overload returns dangling for a temporary vector."
clauses = ["sort"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
#include <vector>
int main() {
  using R = decltype(std::ranges::sort(std::vector<int>{}));
  static_assert(std::is_same_v<R, std::ranges::dangling>);
  return 42;
}
