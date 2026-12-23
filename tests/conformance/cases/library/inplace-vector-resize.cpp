/* cf-test
purpose = "Value-initialize the suffix, shrink and replicate a retained element."
clauses = ["inplace.vector.capacity"]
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
  std::inplace_vector<int, 4> v(2, 21);
  v.resize(4);
  if (v[2] || v[3])
    return 1;
  v.resize(1);
  v.resize(2, v.front());
  return *v.begin() + *v.rbegin();
}
