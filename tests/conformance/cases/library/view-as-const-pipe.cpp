/* cf-test
purpose = "Compose const adaptation with drop and take closures."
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
  int x[] = {5, 40, 2, 7};
  auto f = std::views::drop(1) | std::views::take(2) | std::views::as_const;
  auto v = x | f;
  return v[0] + v[1];
}
