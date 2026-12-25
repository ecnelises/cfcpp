/* cf-test
purpose = "Convert to the const iterator without losing a partial final step."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_stride = 202207 }
*/
#include <ranges>
struct Items : std::ranges::view_interface<Items> {
  int a[3] = {10, 0, 42};
  int *begin() { return a; }
  int *end() { return a + 3; }
  const int *begin() const { return a; }
  const int *end() const { return a + 3; }
};
int main() {
  std::ranges::stride_view v(Items{}, 2);
  const auto &c = v;
  decltype(c.end()) i = v.end();
  static_assert(std::same_as<decltype(*i), const int &>);
  if (c.size() != 2 || c.begin() + 2 != i) return 1;
  return *--i;
}
