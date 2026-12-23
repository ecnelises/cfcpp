/* cf-test
purpose = "Feed a non-common iterator to the range constructor path."
clauses = ["range.as.input.view","range.utility.conv.to"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
#include <vector>
int main() {
  int a[] = {20, 22};
  auto v = a | std::views::as_input | std::ranges::to<std::vector>();
  return v.size() == 2 ? v[0] + v[1] : 1;
}
