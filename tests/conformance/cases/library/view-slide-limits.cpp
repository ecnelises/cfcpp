/* cf-test
purpose = "An empty base and widths exceeding the range yield no window, and equal length yields exactly one."
clauses = ["range.slide.overview", "range.slide.view", "range.slide.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_slide = 202202 }
*/
#include <ranges>
int main() {
  int a[]{20, 22};
  auto e = std::views::slide(std::views::empty<int>, 1);
  auto wide = a | std::views::slide(3);
  if (!e.empty() || !wide.empty() || wide.size() != 0) return 1;
  auto equal = a | std::views::slide(2);
  auto units = a | std::views::slide(1);
  if (equal.size() != 1 || units.size() != 2) return 2;
  return equal.front()[0] + units.back()[0];
}
