/* cf-test
purpose = "Bind an allocator before deducing a container specialization."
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
#include <memory>
int main() {
  int a[] = {20, 22};
  auto make = std::ranges::to<std::vector>(std::allocator<int>{});
  auto v = a | make;
  return v[0] + v[1];
}
