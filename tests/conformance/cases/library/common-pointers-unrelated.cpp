/* cf-test
purpose = "There is no implicit common void pointer fallback for unrelated object pointers"
clauses = ["meta.trans.other","expr.type"]
mode = "constexpr"
*/
#include <type_traits>
template <class T, class U>
concept HasCommon = requires { typename std::common_type_t<T, U>; };
template <class T, class U>
concept HasReference = requires { typename std::common_reference_t<T, U>; };
static_assert(!HasCommon<int *, double *> && !HasReference<int *, double *>);
