/* cf-test
purpose = "Preserve cv-qualification when composing both adaptors."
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
  auto f = std::views::as_const | std::views::as_rvalue;
  auto v = f(a);
  static_assert(std::is_same_v<decltype(*v.begin()), const int &&>);
  return v[0] + v[1];
}
