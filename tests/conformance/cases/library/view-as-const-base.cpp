/* cf-test
purpose = "Access the base of const views by value with both qualifiers."
clauses = ["range.as.const.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_as_const = 202207}
*/
#include <ranges>
#include <type_traits>
#include <utility>
#include <iterator>
int main() {
  int a[] = {40, 2};
  std::ranges::as_const_view v(a);
  auto u = v.base();
  auto r = std::move(v).base();
  u[0] = 40;
  return r[0] + r[1];
}
