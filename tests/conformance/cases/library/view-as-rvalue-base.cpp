/* cf-test
purpose = "Copy or move the base of a deduced as_rvalue_view."
clauses = ["range.as.rvalue.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_as_rvalue = 202207}
*/
#include <ranges>
#include <type_traits>
#include <utility>
#include <iterator>
int main() {
  int a[] = {40, 2};
  std::ranges::as_rvalue_view v(a);
  auto x = v.base();
  auto y = std::move(v).base();
  return x[0] + y[1];
}
