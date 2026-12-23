/* cf-test
purpose = "Throw bad_alloc when emplacement exceeds the fixed capacity."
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
  std::inplace_vector<int, 1> v;
  v.emplace_back(42);
  try {
    v.emplace_back(1);
  } catch (const std::bad_alloc &) {
    return v.back();
  }
  return 1;
}
