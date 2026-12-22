/* cf-test
purpose = "A derived object and its base decay to the base type"
clauses = ["meta.trans.other","expr.cond"]
mode = "constexpr"
*/
#include <type_traits>
struct B {};
struct D : B {};
static_assert(std::is_same_v<std::common_type_t<B, D>, B>);
