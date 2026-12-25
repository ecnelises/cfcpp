/* cf-test
purpose = "A borrowed stride iterator is usable after destruction of its adaptor and keeps the bound."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator", "ranges.syn"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_stride = 202207 }
*/
#include <ranges>
int main() {
  int a[]{20, 8, 22};
  using V = decltype(a | std::views::stride(2));
  static_assert(std::ranges::borrowed_range<V>);
  auto i = (a | std::views::stride(2)).begin();
  auto n = *i++;
  return n + *i;
}
