/* cf-test
purpose = "Deduce deque from a transform view over bounded iota."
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
#include <deque>
int main() {
  auto v = std::views::iota(1, 8) |
           std::views::transform([](int i) { return i * 6; }) |
           std::ranges::to<std::deque>();
  return v.back();
}
