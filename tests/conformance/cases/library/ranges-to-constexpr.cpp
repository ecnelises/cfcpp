/* cf-test
purpose = "Perform container deduction and allocation in constant evaluation."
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
constexpr int f() {
  int a[] = {2, 40};
  auto v = std::ranges::to<std::vector>(a);
  return v[0] + v[1];
}
static_assert(f() == 42);
int main() { return f(); }
