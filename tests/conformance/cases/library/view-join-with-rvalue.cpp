/* cf-test
purpose = "Dereference an xvalue inner range as an lvalue while traversing it."
clauses = ["range.join.with.overview", "range.join.with.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202, __cpp_lib_ranges_as_rvalue = 202207 }
*/
#include <ranges>
int main() {
  int rows[][1]{{1}, {3}};
  auto v = rows | std::views::as_rvalue | std::views::join_with(2);
  static_assert(std::ranges::bidirectional_range<decltype(v)>);
  int n = 0;
  for (int x : v) n = 10 * n + x;
  return n == 123 ? 42 : 1;
}
