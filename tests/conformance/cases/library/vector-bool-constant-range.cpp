/* cf-test
purpose = "View packed bits as a constant range with bool values."
clauses = ["vector.bool","range.as.const"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_as_const = 202207}
*/
#include <vector>
#include <type_traits>
#include <ranges>
int main() {
  std::vector<bool> v{1, 0, 1};
  auto x = v | std::views::as_const;
  static_assert(std::ranges::constant_range<decltype(x)>);
  return x[0] && !x[1] && x[2] ? 42 : 1;
}
