/* cf-test
purpose = "Deduce a multimap with an explicit range allocator."
clauses = ["unord.multimap.overview"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <unordered_map>
#include <utility>
#include <memory>
int main() {
  std::pair<int, int> a[] = {{1, 20}, {2, 22}};
  std::unordered_multimap m(std::from_range, a, 2,
                            std::allocator<std::pair<const int, int>>{});
  return m.find(1)->second + m.find(2)->second;
}
