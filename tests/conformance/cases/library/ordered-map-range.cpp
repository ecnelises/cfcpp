/* cf-test
purpose = "Deduce keys and mapped values from a tagged range of pairs."
clauses = ["map.overview"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <map>
#include <type_traits>
#include <utility>
int main() {
  std::pair<int, int> p[] = {{1, 42}, {2, 21}};
  std::map m(std::from_range, p);
  static_assert(std::is_same_v<decltype(m), std::map<int, int>>);
  return m.at(1);
}
