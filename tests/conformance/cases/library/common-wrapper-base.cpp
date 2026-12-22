/* cf-test
purpose = "Wrapping a derived lvalue preserves conversion to its base reference"
clauses = ["refwrap.common.ref"]
mode = "constexpr"
years = [23,26]
reference_requires = { __cpp_lib_common_reference_wrapper = 202302 }
*/
#include <functional>
using W = std::reference_wrapper<int>;
struct Base {};
struct D : Base {};
using R = std::reference_wrapper<D>;
static_assert(std::is_same_v<std::common_reference_t<R, Base &>, Base &>);
