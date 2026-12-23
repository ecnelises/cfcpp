/* cf-test
purpose = "Forward a range size hint through both view types."
clauses = ["range.as.const.view"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_ranges_reserve_hint = 202502}
*/
#include <ranges>
#include <type_traits>
#include <iterator>
int main() {
  int a[] = {40, 2};
  auto v = std::views::as_rvalue(a);
  std::ranges::as_const_view c(a);
  return v.reserve_hint() == 2 && c.reserve_hint() == 2 ? *v.begin() + c[1] : 0;
}
