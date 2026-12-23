/* cf-test
purpose = "Recursively convert the rows of a multidimensional built-in array."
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
  int a[][2] = {{1, 20}, {22, 2}};
  auto v = std::ranges::to<std::vector<std::vector<int>>>(a);
  return v[0][1] + v[1][0];
}
