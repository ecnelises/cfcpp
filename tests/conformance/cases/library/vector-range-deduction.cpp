/* cf-test
purpose = "Deduce the range value type from a tagged constructor."
clauses = ["vector.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <vector>
#include <type_traits>
int main() {
  int a[] = {40, 2};
  std::vector v(std::from_range, a);
  static_assert(std::is_same_v<decltype(v), std::vector<int>>);
  return v[0] + v[1];
}
