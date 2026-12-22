/* cf-test
purpose = "Function types decay in common_type and retain reference identity in common_reference"
clauses = ["meta.trans.other","conv.func"]
mode = "constexpr"
*/
#include <type_traits>
using F = void(int);
static_assert(std::is_same_v<std::common_type_t<F, F>, F *>);
static_assert(std::is_same_v<std::common_reference_t<F &, F &>, F &>);
