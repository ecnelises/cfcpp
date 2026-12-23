/* cf-test
purpose = "Convert string views to owning strings in a nested conversion."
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
#include <string>
#include <string_view>
int main() {
  std::string_view a[] = {"one", "two"};
  auto v = a | std::ranges::to<std::vector<std::string>>();
  return v[0] == "one" && v[1] == "two" ? 42 : 1;
}
