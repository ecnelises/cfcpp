/* cf-test
purpose = "A disjunction stops at the first true predicate and preserves its integer value"
clauses = ["meta.logical"]
mode = "constexpr"
*/
#include <type_traits>
struct No {};
using X = std::integral_constant<int, 2>;
static_assert(std::conjunction<std::true_type, X>::value == 2);
static_assert(std::disjunction<std::false_type, X, No>::value == 2);
