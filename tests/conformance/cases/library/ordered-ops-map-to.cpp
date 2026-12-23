/* cf-test
purpose = "Convert a range of pairs into a map."
clauses = ["map.cons","range.utility.conv.to"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_to_container = 202202}
*/
#include <map>
#include <utility>
#include <ranges>
int main() {
  std::pair<int, int> a[] = {{1, 20}, {2, 22}};
  auto m = std::ranges::to<std::map<int, int>>(a);
  return m.at(1) + m.at(2);
}
