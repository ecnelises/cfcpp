/* cf-test
purpose = "Mixed references reduce left to right without stripping the intermediate category"
clauses = ["meta.trans.other","dcl.init.ref"]
mode = "constexpr"
*/
#include <type_traits>
static_assert(
    std::is_same_v<std::common_reference_t<int &, int &&>, const int &>);
static_assert(
    std::is_same_v<std::common_reference_t<int &, const int &, int &&>,
                   const int &>);
