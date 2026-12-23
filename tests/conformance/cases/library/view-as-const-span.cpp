/* cf-test
purpose = "Preserve the static extent of a span while adding const."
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
#include <span>
int main() {
  int a[] = {40, 2};
  std::span<int, 2> s(a);
  auto r = s | std::views::as_const;
  static_assert(std::is_same_v<decltype(r), std::span<const int, 2>>);
  return r[0] + r[1];
}
