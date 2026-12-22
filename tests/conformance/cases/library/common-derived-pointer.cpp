/* cf-test
purpose = "Pointers to related classes combine qualification and base conversion"
clauses = ["meta.trans.other","expr.type"]
mode = "constexpr"
*/
#include <type_traits>
struct B {};
struct D : B {};
static_assert(std::is_same_v<std::common_type_t<B *, const D *>, const B *>);
