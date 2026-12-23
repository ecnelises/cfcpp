/* cf-test
purpose = "Preserve the specialization of an already constant range."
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
  auto i = std::views::iota(40, 43);
  auto v = i | std::views::as_const;
  static_assert(std::is_same_v<decltype(v), decltype(i)>);
  return *v.begin() + int(v.size()) - 1;
}
