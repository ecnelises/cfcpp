/* cf-test
purpose = "A conjunction inherits the selected predicate including its non-boolean value"
clauses = ["meta.logical"]
mode = "constexpr"
*/
#include <type_traits>
using X = std::integral_constant<int, 2>;
static_assert(std::is_base_of_v<X, std::conjunction<X, X>>);
static_assert(!std::negation_v<X>);
static_assert(std::conjunction<X>::value == 2);
