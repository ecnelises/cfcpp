/* cf-test
purpose = "Convert three nested array extents to vectors recursively."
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
  int a[][1][2] = {{{20, 22}}, {{5, 6}}};
  using Row = std::vector<int>;
  using Grid = std::vector<Row>;
  auto v = std::ranges::to<std::vector<Grid>>(a);
  return v[0][0][0] + v[0][0][1];
}
