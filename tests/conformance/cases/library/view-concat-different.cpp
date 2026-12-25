/* cf-test
purpose = "Swapping through distinct iterator types exchanges the common references."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
int main() {
  int a[]{20}, b[]{1, 22};
  auto keep = b | std::views::filter([](int x) { return x > 1; });
  auto v = std::views::concat(a, keep);
  auto i = v.begin();
  auto j = i++;
  std::ranges::iter_swap(j, i);
  return b[1] == 20 && a[0] == 22 ? *i + *j : 0;
}
