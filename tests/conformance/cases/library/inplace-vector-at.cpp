/* cf-test
purpose = "Check at against size rather than capacity."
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
  std::inplace_vector<int, 4> v{42};
  try {
    v.at(1) = 7;
  } catch (const std::out_of_range &) {
    return v.at(0);
  }
  return 1;
}
