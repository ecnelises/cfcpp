/* cf-test
purpose = "Construct inline storage from a dynamically allocated vector."
clauses = ["inplace.vector.cons","expr.const"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
#include <vector>
int main() {
  std::vector<int> a{40, 2};
  std::inplace_vector<int, 3> v(std::from_range, a);
  return v[0] + v[1];
}
