/* cf-test
purpose = "Stabilize an aliased value before replacing an overlapping sequence."
clauses = ["inplace.vector.overview"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
int main() {
  std::inplace_vector<int, 6> v{0, 1, 21};
  v.assign(2, v[2]);
  if (v[1] != 21 || v.size() != 2)
    return 1;
  v = {40, 2};
  return v[0] + v[1];
}
