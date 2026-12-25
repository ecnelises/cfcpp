/* cf-test
purpose = "Step backward through common bidirectional ranges without an exact size."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
int main() {
  int a[]{20, 0}, b[]{0, 22};
  auto keep = std::views::filter([](int x) { return x != 0; });
  auto v = std::views::concat(a | keep, b | keep);
  static_assert(std::ranges::bidirectional_range<decltype(v)>);
  static_assert(!std::ranges::random_access_range<decltype(v)>);
  auto i = v.end();
  int n = *--i;
  auto old = i--;
  return old != i && i == v.begin() ? n + *i : 0;
}
