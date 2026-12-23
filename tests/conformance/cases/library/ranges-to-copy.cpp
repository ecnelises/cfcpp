/* cf-test
purpose = "Keep a converted lvalue range independent of the original object."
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
  std::vector<int> src{2, 42};
  auto v = std::ranges::to<std::vector>(src);
  src[1] = 0;
  return v[1];
}
