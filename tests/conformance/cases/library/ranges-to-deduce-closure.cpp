/* cf-test
purpose = "Deduce the container after applying the closure to a range."
clauses = ["range.utility.conv.adaptors","range.utility.conv.to"]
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
  int a[] = {20, 22};
  auto v = a | std::ranges::to<std::vector>();
  static_assert(std::is_same_v<decltype(v), std::vector<int>>);
  return v[0] + v[1];
}
