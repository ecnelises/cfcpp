/* cf-test
purpose = "Check window count, ordering, jumps and the final complete window with a const adaptor."
clauses = ["range.slide.overview", "range.slide.view", "range.slide.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_slide = 202202 }
*/
#include <ranges>
int main() {
  int a[]{20, 7, 5, 9, 22};
  const auto v = a | std::views::slide(3);
  auto b = v.begin(), e = v.end();
  if (v.size() != 3 || e - b != 3 || b - e != -3 || b >= e) return 1;
  if (2 + b != e - 1 || b[1][0] != 7 || (b <=> e) >= 0) return 2;
  auto last = e--;
  if (last != v.end() || *e[0].begin() != 5) return 3;
  return (*b)[0] + (*e)[2];
}
