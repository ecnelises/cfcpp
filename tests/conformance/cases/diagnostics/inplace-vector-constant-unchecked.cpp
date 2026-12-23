/* cf-test
purpose = "Detect unmet unchecked emplacement requirements in constant evaluation."
clauses = ["inplace.vector.modifiers","expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
constexpr int test() {
  std::inplace_vector<int, 2> v{1, 2};
  v.unchecked_emplace_back(42); // cf-fail
  return v[0];
}
static_assert(test() == 1);
