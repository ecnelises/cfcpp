/* cf-test
purpose = "Swap elements in different segments that use the same iterator type."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
int main() {
  int a[]{20}, b[]{22};
  auto v = std::views::concat(a, b);
  auto i = v.begin();
  auto j = i+1;
  std::ranges::iter_swap(i, j);
  if (a[0] != 22 || b[0] != 20) return 1;
  return *i + *j;
}
