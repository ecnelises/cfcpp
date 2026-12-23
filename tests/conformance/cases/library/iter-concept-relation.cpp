/* cf-test
purpose = "Combine indirect common references and ranges comparison relations"
clauses = ["indirectcallable.indirectinvocable","iterator.synopsis"]
mode = "constexpr"
*/
#include <iterator>
static_assert(
    std::same_as<std::iter_common_reference_t<const int *>, const int &>);
static_assert(std::indirect_equivalence_relation<std::ranges::equal_to, int *>);
static_assert(std::indirect_strict_weak_order<std::ranges::less, int *>);
