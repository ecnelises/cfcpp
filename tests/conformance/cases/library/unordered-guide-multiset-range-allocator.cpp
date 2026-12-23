/* cf-test
purpose = "Deduce an explicit allocator after a tagged range and bucket count."
clauses = ["unord.multiset.overview"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <unordered_set>
#include <memory>
int main() {
  int a[] = {20, 22};
  std::unordered_multiset s(std::from_range, a, 10, std::allocator<int>{});
  return *s.find(20) + *s.find(22);
}
