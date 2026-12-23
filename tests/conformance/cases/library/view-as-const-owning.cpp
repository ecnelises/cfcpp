/* cf-test
purpose = "Preserve ownership of a temporary vector in a constant view."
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
#include <vector>
int main() {
  auto v = std::vector<int>{40, 2} | std::views::as_const;
  static_assert(!std::ranges::borrowed_range<decltype(v)>);
  static_assert(std::ranges::constant_range<decltype(v)>);
  return v[0] + v[1];
}
