/* cf-test
purpose = "Reference wrappers behave as the wrapped lvalue in either argument position"
clauses = ["refwrap.common.ref"]
mode = "constexpr"
years = [23,26]
reference_requires = { __cpp_lib_common_reference_wrapper = 202302 }
*/
#include <functional>
using W = std::reference_wrapper<int>;
static_assert(std::is_same_v<std::common_reference_t<W, int &>, int &>);
static_assert(std::is_same_v<std::common_reference_t<int &, const W &>, int &>);
