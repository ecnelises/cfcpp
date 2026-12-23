/* cf-test
purpose = "Convert a built-in array to an explicit container specialization."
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
  int a[] = {20, 22};
  auto v = std::ranges::to<std::vector<long>>(a);
  return v[0] + v[1];
}
