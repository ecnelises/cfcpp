/* cf-test
purpose = "Convert prvalue elements from a named transform view."
clauses = ["range.utility.conv.to"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_to_container = 202202}
*/
#include <ranges>
#include <vector>
#include <type_traits>
int main() {
  int a[] = {10, 11};
  auto v = std::views::transform(a, [](int i) { return i * 2; });
  auto c = std::ranges::to<std::vector<int>>(v);
  return c[0] + c[1];
}
