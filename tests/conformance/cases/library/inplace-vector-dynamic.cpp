/* cf-test
purpose = "Reject excess dynamic extent at run time instead of rejecting the range type."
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
#include <span>
int main() {
  int a[] = {1, 2, 3};
  std::span<int> s(a);
  try {
    std::inplace_vector<int, 2> v(std::from_range, s);
  } catch (const std::bad_alloc &) {
    return 42;
  }
  return 1;
}
