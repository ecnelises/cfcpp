/* cf-test
purpose = "Reject excess initializer elements in a constant object."
clauses = ["inplace.vector.overview","expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
constexpr std::inplace_vector<int, 1> v{1, 2}; // cf-fail
