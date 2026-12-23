/* cf-test
purpose = "Enforce the constant range bound of a built-in array."
clauses = ["inplace.vector.cons"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {1, 2, 3};
  std::inplace_vector<int, 2> v(std::from_range, a); // cf-fail
  return 0;
}
