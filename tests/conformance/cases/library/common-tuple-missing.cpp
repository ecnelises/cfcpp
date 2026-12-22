/* cf-test
purpose = "Unequal lengths and unrelated element types fail by substitution"
clauses = ["tuple.common.ref","tuple.like"]
mode = "constexpr"
years = [23,26]
*/
#include <tuple>
template <class T, class U>
concept Has = requires { typename std::common_type_t<T, U>; };
struct X {};
static_assert(!Has<std::tuple<int>, std::tuple<X>>);
static_assert(!Has<std::tuple<int>, std::tuple<>>);
