/* cf-test
purpose = "The stream keeps its single-pass traversal and reports the index after advancing."
clauses = ["range.enumerate.overview", "range.enumerate.view", "range.enumerate.iterator", "range.enumerate.sentinel"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_enumerate = 202302 }
*/
#include <ranges>
#include <sstream>
#include <tuple>
int main() {
  std::istringstream in("20 21");
  auto v = std::views::istream<int>(in) | std::views::enumerate;
  static_assert(std::ranges::input_range<decltype(v)> && !std::ranges::forward_range<decltype(v)>);
  auto i = v.begin();
  static_assert(std::same_as<decltype(i++), void>);
  int n = 0;
  while (i != v.end()) {
    auto [index, x] = *i;
    n += x + index;
    i++;
  }
  return i.index() == 2 ? n : 0;
}
