/* cf-test
purpose = "Replace values from a range after constructing from two iterators."
clauses = ["inplace.vector.cons"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
#include <array>
int main() {
  std::array<int, 2> a{2, 40};
  std::inplace_vector<int, 5> v(a.begin(), a.end());
  int b[] = {3};
  v.append_range(b);
  if (v[2] != 3)
    return 1;
  v.assign_range(a);
  return v[0] + v[1];
}
