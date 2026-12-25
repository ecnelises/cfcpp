/* cf-test
purpose = "A single-pass inner range disables multi-pass traversal and postfix copies."
clauses = ["range.join.with.overview", "range.join.with.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
#include <sstream>
int main() {
  std::istringstream a("1 2"), b("3 4");
  std::ranges::istream_view<int> rows[]{std::views::istream<int>(a), std::views::istream<int>(b)};
  auto v = rows | std::views::join_with(5);
  static_assert(std::ranges::input_range<decltype(v)>);
  static_assert(!std::ranges::forward_range<decltype(v)>);
  auto i = v.begin();
  static_assert(std::same_as<decltype(i++), void>);
  int n = 0;
  for (; i != v.end(); i++) n = 10 * n + *i;
  return n == 12534 ? 42 : 1;
}
