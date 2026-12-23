/* cf-test
purpose = "Deduce a map from a tagged range of pairs."
clauses = ["unord.map.overview"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <unordered_map>
#include <utility>
int main() {
  std::pair<int, int> a[] = {{1, 20}, {2, 22}};
  std::unordered_map m(std::from_range, a);
  return m[1] + m[2];
}
