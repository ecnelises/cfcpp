/* cf-test
purpose = "Resolve the right-hand template-id of an imported alias in its defining namespace."
clauses = ["temp.alias", "namespace.udecl"]
mode = "constexpr"
*/
#include <type_traits>
namespace n { inline namespace v { namespace detail {
using std::enable_if_t;
template<class> struct is_box : std::false_type {};
template<> struct is_box<long> : std::true_type {};
template<class A, class T, class = void> struct has : std::false_type {};
template<class A, class T>
struct has<A,T,enable_if_t<!is_box<T>::value>> : std::true_type { using type = int; };
}}}
struct Box {};
static_assert(n::detail::has<Box,int>::value);
static_assert(!n::detail::has<Box,long>::value);
