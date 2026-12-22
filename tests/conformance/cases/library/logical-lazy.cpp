/* cf-test
purpose = "Logical traits must not inspect an incomplete predicate after the decisive one"
clauses = ["meta.logical"]
mode = "constexpr"
*/
#include <type_traits>
struct No;
static_assert(!std::conjunction_v<std::true_type, std::false_type, No>);
static_assert(std::disjunction_v<std::true_type, No>);
