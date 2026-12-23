/* cf-test
purpose = "Enforce a constant span extent without reading a pointer."
clauses = ["inplace.vector.cons"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
#include <span>
int main() {
  int a[] = {1, 2, 3};
  std::span<int, 3> s(a);
  std::inplace_vector<int, 2> v(std::from_range, s); // cf-fail
  return 0;
}
