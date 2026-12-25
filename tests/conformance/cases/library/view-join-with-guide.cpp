/* cf-test
purpose = "Deduce a single_view for an element delimiter and ref_view for an array."
clauses = ["range.join.with.overview", "range.join.with.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
int main() {
  int rows[][1]{{1}, {2}}, p[]{3, 4};
  std::ranges::join_with_view a(rows, 8);
  std::ranges::join_with_view b(rows, p);
  using Base = std::ranges::ref_view<int[2][1]>;
  static_assert(std::same_as<decltype(a), std::ranges::join_with_view<Base, std::ranges::single_view<int>>>);
  static_assert(std::same_as<decltype(b), std::ranges::join_with_view<Base, std::ranges::ref_view<int[2]>>>);
  return a.base().begin() == rows && b.base().begin() == rows ? 42 : 1;
}
