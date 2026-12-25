/* cf-test
purpose = "An unsized common forward base produces a distinct sentinel."
clauses = ["range.enumerate.overview", "range.enumerate.view", "range.enumerate.iterator", "range.enumerate.sentinel"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_enumerate = 202302 }
*/
#include <ranges>
#include <tuple>
int main() {
  int a[]{19, 0, 22};
  auto r = a | std::views::filter([](int x) { return x != 0; });
  static_assert(std::ranges::common_range<decltype(r)>);
  auto v = r | std::views::enumerate;
  static_assert(!std::ranges::common_range<decltype(v)>);
  int n = 0;
  for (auto [k, x] : v) n += x + k;
  return n;
}
