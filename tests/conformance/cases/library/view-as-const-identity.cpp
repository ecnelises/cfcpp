/* cf-test
purpose = "Avoid adding nested adaptors to a const array."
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
  const int a[] = {40, 2};
  auto v = a | std::views::as_const;
  static_assert(std::is_same_v<decltype(v), std::views::all_t<decltype((a))>>);
  return v[0] + v[1];
}
