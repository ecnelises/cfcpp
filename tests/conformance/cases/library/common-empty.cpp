/* cf-test
purpose = "Empty packs and ill-formed pairs do not define type and stop reduction"
clauses = ["meta.trans.other"]
mode = "constexpr"
*/
#include <type_traits>
template <class... T>
concept CT = requires { typename std::common_type_t<T...>; };
template <class... T>
concept CR = requires { typename std::common_reference_t<T...>; };
struct X {};
static_assert(!CT<> && !CR<> && !CT<X, int> && !CR<X, int> &&
              !CT<X, int, short> && !CR<int, X, long>);
