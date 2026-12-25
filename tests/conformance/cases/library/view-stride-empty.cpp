/* cf-test
purpose = "The empty range and a stride wider than the input require no past-the-end dereference."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_stride = 202207 }
*/
#include <ranges>
int main() {
  int data[]{42, 1};
  auto v = std::views::stride(data, 20);
  std::ranges::empty_view<int> none;
  auto e = none | std::views::stride(17);
  if (!e.empty() || e.size() != 0 || v.size() != 1) return 1;
  auto i = v.begin();
  ++i;
  return i == v.end() ? *--i : 2;
}
