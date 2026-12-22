/* cf-test
purpose = "The same_as, convertible_to and totally_ordered concepts accept and reject fundamental types as specified."
clauses = ["concept.same","concept.convertible","concept.totallyordered"]
mode = "constexpr"
*/
#include <concepts>
static_assert(std::same_as<int, int> && !std::same_as<int, unsigned>);
static_assert(std::convertible_to<short, int> && !std::convertible_to<int*, int>);
static_assert(std::totally_ordered<unsigned>);
