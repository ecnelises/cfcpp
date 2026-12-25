/* cf-test
purpose = "Forward iter_move and iter_swap to the selected positions in the base."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_stride = 202207 }
*/
#include <ranges>
int main() {
  int a[]{0, 7, 42};
  auto v = a | std::views::stride(2);
  auto it = v.begin();
  static_assert(std::same_as<decltype(std::ranges::iter_move(it)), int &&>);
  static_assert(std::same_as<decltype(*it), int &>);
  static_assert(noexcept(it.base()) && noexcept(v.stride()));
  std::ranges::iter_swap(it, it + 1);
  return a[2] == 0 && a[1] == 7 ? a[0] : 1;
}
