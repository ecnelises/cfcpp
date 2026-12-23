/* cf-test
purpose = "Read a non-reference yielding view in a tagged constructor."
clauses = ["vector.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <vector>
#include <type_traits>
#include <ranges>
int main() {
  auto r = std::views::iota(20, 23);
  std::vector<int> x(std::from_range, r);
  x.append_range(r);
  return x[0] + x[5];
}
