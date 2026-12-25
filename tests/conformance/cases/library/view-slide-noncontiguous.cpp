/* cf-test
purpose = "A random-access noncontiguous iterator yields a counted random-access subrange with writable references."
clauses = ["range.slide.overview", "range.slide.view", "range.slide.iterator", "range.stride.overview"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_slide = 202202, __cpp_lib_ranges_stride = 202207 }
*/
#include <ranges>
int main() {
  int a[]{1, 0, 20, 0, 22};
  auto pipe = std::views::stride(2) | std::views::slide(2);
  auto v = a | pipe;
  auto pair = v[1];
  static_assert(std::ranges::random_access_range<decltype(pair)>);
  static_assert(!std::ranges::contiguous_range<decltype(pair)>);
  return pair[0] + pair[1];
}
