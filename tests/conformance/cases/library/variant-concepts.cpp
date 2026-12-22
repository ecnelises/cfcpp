/* cf-test
purpose = "Category conversion distinguishes strong and partial comparisons"
clauses = ["cmp.concept","cmp.common"]
mode = "constexpr"
*/
#include <variant>
static_assert(std::three_way_comparable<int>);
static_assert(std::three_way_comparable_with<short, int, std::strong_ordering>);
static_assert(!std::three_way_comparable<float, std::strong_ordering>);
