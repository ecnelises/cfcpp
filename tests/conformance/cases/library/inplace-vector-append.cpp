/* cf-test
purpose = "Return references to elements inserted in inline storage."
clauses = ["inplace.vector.modifiers"]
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
  std::inplace_vector<int, 4> v;
  v.push_back(40);
  v.emplace_back(2);
  return v.front() + v.back();
}
