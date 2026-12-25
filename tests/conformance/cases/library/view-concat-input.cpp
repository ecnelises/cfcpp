/* cf-test
purpose = "A move-only iterator reduces the traversal to input and suppresses a common end."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
#include <sstream>
int main() {
  int a[]{20}, b[]{22};
  std::istringstream in("0");
  auto v = std::views::concat(a, std::views::istream<int>(in), b);
  static_assert(std::ranges::input_range<decltype(v)>);
  static_assert(!std::ranges::forward_range<decltype(v)>);
  static_assert(!std::ranges::common_range<decltype(v)>);
  int n = 0;
  for (int i : v)
    n += i;
  return n;
}
