/* cf-test
purpose = "The largest positive stride has a representable quotient and a partially consumed final step."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_stride = 202207 }
*/
#include <ranges>
#include <limits>
int main() {
  int a[]{42, 0};
  using D = std::ranges::range_difference_t<decltype(a)>;
  auto v = std::views::stride(a, std::numeric_limits<D>::max());
  auto it = v.begin() + 1;
  if (it != v.end() || v.size() != 1 || it - v.begin() != 1) return 1;
  it -= 1;
  return *it;
}
