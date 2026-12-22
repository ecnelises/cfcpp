/* cf-test
purpose = "A partial specialization can replace the first type argument while preserving the deduced template and all trailing arguments."
clauses = ["temp.deduct.type","temp.arg.template","temp.variadic"]
mode = "constexpr"
*/
#include <type_traits>
template<class T, class U, class V> struct Product {};
template<class X, class U> struct Replace;
template<class U, template<class, class...> class C, class T, class... Tail>
struct Replace<C<T, Tail...>, U> { using type = C<U, Tail...>; };
using Rebound = Replace<Product<int, char, float>, long>::type;
static_assert(std::is_same_v<Rebound, Product<long, char, float>>);
