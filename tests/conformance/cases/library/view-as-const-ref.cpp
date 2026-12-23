/* cf-test
purpose = "Refer to the const range underlying a reference view."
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
#include <vector>
int main() {
  std::vector<int> v{20, 22};
  auto a = std::views::all(v);
  auto r = a | std::views::as_const;
  static_assert(std::is_same_v<decltype(r),
                               std::ranges::ref_view<const std::vector<int>>>);
  v[0] = 20;
  return r[0] + r[1];
}
