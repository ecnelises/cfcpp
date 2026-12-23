/* cf-test
purpose = "Transfer ownership into a vector from a view of xvalues."
clauses = ["vector.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <vector>
#include <type_traits>
#include <memory>
#include <ranges>
int main() {
  std::unique_ptr<int> a[] = {std::make_unique<int>(42)};
  std::vector<std::unique_ptr<int>> v(std::from_range,
                                      a | std::views::as_rvalue);
  return !a[0] ? *v.front() : 1;
}
