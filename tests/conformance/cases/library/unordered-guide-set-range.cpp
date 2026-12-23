/* cf-test
purpose = "Deduce the key type from a tagged range."
clauses = ["unord.set.overview"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <unordered_set>
int main() {
  int a[] = {20, 22};
  std::unordered_set s(std::from_range, a);
  return *s.find(20) + *s.find(22);
}
