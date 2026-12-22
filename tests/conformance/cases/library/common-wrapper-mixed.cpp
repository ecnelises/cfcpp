/* cf-test
purpose = "Mixed wrapper and object categories can yield a const lvalue reference"
clauses = ["refwrap.common.ref"]
mode = "constexpr"
years = [23,26]
reference_requires = { __cpp_lib_common_reference_wrapper = 202302 }
*/
#include <functional>
using W = std::reference_wrapper<int>;
static_assert(
    std::is_same_v<std::common_reference_t<W &, const int &>, const int &>);
static_assert(std::is_same_v<std::common_reference_t<W, int &&>, const int &>);
