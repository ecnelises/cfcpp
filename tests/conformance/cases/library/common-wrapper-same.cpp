/* cf-test
purpose = "Two wrappers retain the ordinary common reference of the wrapper objects"
clauses = ["refwrap.common.ref","meta.trans.other"]
mode = "constexpr"
years = [23,26]
reference_requires = { __cpp_lib_common_reference_wrapper = 202302 }
*/
#include <functional>
using W = std::reference_wrapper<int>;
static_assert(std::is_same_v<std::common_reference_t<W, W>, W>);
static_assert(
    std::is_same_v<std::common_reference_t<const W &, W &>, const W &>);
