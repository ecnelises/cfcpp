/* cf-test
purpose = "A false enable_if remains a valid class, with no member named type."
clauses = ["meta.trans.other"]
mode = "constexpr"
*/
#include <type_traits>
template <class T> concept HasType = requires { typename T::type; };
static_assert(!HasType<std::enable_if<false>>);
static_assert(HasType<std::enable_if<true>>);
static_assert(std::is_same_v<std::enable_if_t<true, int>, int>);
static_assert(std::is_same_v<std::conditional_t<false, void, int>, int>);
