/* cf-test
purpose = "Restore the live prefix after an insertion exceeds capacity."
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
  std::inplace_vector<int, 3> v{40, 2};
  int a[] = {3, 4};
  try {
    v.insert(v.begin(), a, a + 2);
  } catch (const std::bad_alloc &) {
    return v.size() == 2 ? v[0] + v[1] : 1;
  }
  return 2;
}
