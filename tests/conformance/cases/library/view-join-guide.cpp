/* cf-test
purpose = "The deduction guide wraps the lvalue source in a ref_view."
clauses = ["range.join.overview", "range.join.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[][2]{{1, 2}, {3, 4}};
  std::ranges::join_view v(a);
  using Base = std::ranges::ref_view<int[2][2]>;
  static_assert(std::same_as<decltype(v), std::ranges::join_view<Base>>);
  return &v.base().base() == &a ? 42 : 1;
}
