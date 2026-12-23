/* cf-test
purpose = "Avoid evaluating the transformation for an empty range."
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
  int count = 0;
  auto v = std::views::empty<int> | std::views::transform([&](int i) {
             ++count;
             return i;
           }) |
           std::ranges::to<std::vector>();
  return count == 0 && v.empty() ? 42 : 1;
}
