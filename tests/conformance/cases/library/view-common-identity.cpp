/* cf-test
purpose = "Applying common to a common range returns the all view and keeps the original references."
clauses = ["range.common.overview", "range.common.view", "range.all"]
mode = "constexpr"
*/
#include <ranges>
constexpr bool test() {
  int a[]{1, 2, 3};
  auto v = a | std::views::common;
  static_assert(std::same_as<decltype(v), std::views::all_t<decltype((a))>>);
  static_assert(std::same_as<decltype(v | std::views::common), decltype(v)>);
  v[1] = 42;
  return a[1] == 42 && v.begin() == a && v.end() == a + 3;
}
static_assert(test());
