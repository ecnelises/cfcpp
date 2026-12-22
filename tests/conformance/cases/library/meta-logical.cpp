/* cf-test
purpose = "Logical type traits provide identities and combine predicates."
clauses = ["meta.logical"]
mode = "constexpr"
*/
#include <type_traits>
static_assert(std::conjunction_v<>);
static_assert(!std::disjunction_v<>);
static_assert(std::conjunction_v<std::true_type, std::true_type>);
static_assert(std::negation_v<std::false_type>);
