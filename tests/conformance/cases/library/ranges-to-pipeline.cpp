/* cf-test
purpose = "Compose filter and transform adaptors with a terminal conversion."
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
  int a[] = {3, 10, 11};
  auto make = std::views::filter([](int i) { return i > 5; }) |
              std::views::transform([](int i) { return 2 * i; }) |
              std::ranges::to<std::vector>();
  auto v = a | make;
  return v[0] + v[1];
}
