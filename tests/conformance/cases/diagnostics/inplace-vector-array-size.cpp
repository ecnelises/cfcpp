/* cf-test
purpose = "Enforce a constant size obtained through a standard array member."
clauses = ["inplace.vector.cons"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
#include <array>
int main() {
  std::array<int, 3> a{1, 2, 3};
  std::inplace_vector<int, 2> v(std::from_range, a); // cf-fail
  return 0;
}
