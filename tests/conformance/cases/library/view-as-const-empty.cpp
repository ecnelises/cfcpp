/* cf-test
purpose = "Preserve the empty view specialization with const elements."
clauses = ["range.as.const.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_as_const = 202207}
*/
#include <ranges>
#include <type_traits>
#include <iterator>
int main() {
  auto v = std::views::empty<int> | std::views::as_const;
  static_assert(
      std::is_same_v<decltype(v), std::ranges::empty_view<const int>>);
  return v.empty() ? 42 : 1;
}
