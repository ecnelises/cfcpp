/* cf-test
purpose = "Wrap mutable arrays with a const-qualified reference view."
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
  int a[] = {40, 2};
  auto v = std::views::as_const(a);
  static_assert(std::ranges::constant_range<decltype(v)>);
  static_assert(
      std::is_same_v<decltype(v), std::ranges::ref_view<const int[2]>>);
  return v[0] + v[1];
}
