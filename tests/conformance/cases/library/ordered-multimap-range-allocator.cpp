/* cf-test
purpose = "Deduce a multimap with a tagged range and allocator."
clauses = ["multimap.overview"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <map>
#include <memory>
#include <utility>
int main() {
  std::pair<int, int> p[] = {{1, 42}, {2, 21}};
  std::multimap m(std::from_range, p,
                  std::allocator<std::pair<const int, int>>{});
  return m.begin()->second;
}
