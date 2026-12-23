/* cf-test
purpose = "Reapplying as_rvalue preserves the view type."
clauses = ["range.as.rvalue.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_as_rvalue = 202207}
*/
#include <ranges>
#include <type_traits>
#include <iterator>
int main() {
  int a[] = {40, 2};
  auto v = a | std::views::as_rvalue;
  auto r = v | std::views::as_rvalue;
  static_assert(std::is_same_v<decltype(v), decltype(r)>);
  return *r.begin() + r[1];
}
