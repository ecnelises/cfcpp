/* cf-test
purpose = "A tuple of references from zip still refers to the source arrays."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator", "range.zip.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
int main() {
  int a[]{1, 2};
  int b[]{20, 21};
  auto v = std::views::zip(a, b) | std::views::values;
  static_assert(std::same_as<decltype(v[1]), int&>);
  ++v[1];
  return v.front() + b[1];
}
