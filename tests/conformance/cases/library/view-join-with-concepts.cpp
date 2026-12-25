/* cf-test
purpose = "A common bidirectional source yields a common, bidirectional, unsized view."
clauses = ["range.join.with.overview", "range.join.with.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
int main() {
  int rows[][2]{{1, 2}, {3, 4}};
  auto v = std::views::join_with(rows, 0);
  using R = decltype(v);
  static_assert(std::ranges::view<R> && std::ranges::common_range<R>);
  static_assert(std::ranges::bidirectional_range<R> && !std::ranges::random_access_range<R>);
  static_assert(!std::ranges::sized_range<R> && !std::ranges::borrowed_range<R>);
  static_assert(std::same_as<std::ranges::range_reference_t<R>, int &>);
  static_assert(std::same_as<std::ranges::range_rvalue_reference_t<R>, int &&>);
  static_assert(std::same_as<std::ranges::range_value_t<R>, int>);
  return v.front() == 1 && v.back() == 4 ? 42 : 1;
}
