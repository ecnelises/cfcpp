/* cf-test
purpose = "An exact multiple has no missing step and the reversed traversal reaches the first element."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_stride = 202207 }
*/
#include <ranges>
int main() {
  int a[]{10, 40, 32, 7};
  auto pipe = std::views::stride(2) | std::views::reverse;
  auto v = a | pipe;
  return v[0] == 32 && v[1] == 10 ? v[0] + v[1] : 0;
}
