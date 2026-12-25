/* cf-test
purpose = "Use a sized default sentinel for a non-common base."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_stride = 202207 }
*/
#include <ranges>
int main() {
  int a[]{0, 1, 42};
  using I = std::counted_iterator<int *>;
  auto src = std::ranges::subrange(I(a, 3), std::default_sentinel);
  auto v = std::views::stride(src, 2);
  static_assert(!std::ranges::common_range<decltype(v)>);
  auto i = v.begin();
  if (v.end() - i != 2 || i - v.end() != -2) return 1;
  ++i;
  if (v.end() - i != 1) return 2;
  return *i;
}
