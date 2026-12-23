/* cf-test
purpose = "Associated type aliases retain const only in the reference type"
clauses = ["iterator.traits","readable.traits","incrementable.traits"]
mode = "constexpr"
*/
#include <iterator>
static_assert(
    std::is_same_v<std::iter_difference_t<const int *>, std::ptrdiff_t>);
static_assert(std::is_same_v<std::iter_reference_t<const int *>, const int &>);
static_assert(std::is_same_v<std::iter_value_t<const int *>, int>);
