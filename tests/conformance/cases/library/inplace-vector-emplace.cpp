/* cf-test
purpose = "Shift move-only elements around a newly emplaced unique pointer."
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
#include <memory>
int main() {
  std::inplace_vector<std::unique_ptr<int>, 3> v;
  v.emplace_back(new int(2));
  auto it = v.emplace(v.begin(), new int(40));
  return **it + *v.back();
}
