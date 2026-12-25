/* cf-test
purpose = "A move-only outer iterator lives in the view for single-pass traversal."
clauses = ["range.join.with.overview", "range.join.with.sentinel"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
#include <sstream>
#include <string>
int main() {
  std::istringstream source("one two three");
  auto words = std::views::istream<std::string>(source);
  auto v = words | std::views::join_with(' ');
  using R = decltype(v);
  static_assert(std::ranges::input_range<R> && !std::ranges::forward_range<R>);
  static_assert(!std::ranges::range<const R>);
  std::string s;
  for (char c : v) s += c;
  return s == "one two three" ? 42 : 1;
}
