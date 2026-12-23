/* cf-test
purpose = "Reversing a literal zero comparison inverts the strong ordering category and every strict inequality."
clauses = ["cmp.strongord"]
mode = "constexpr"
*/
#include <compare>
using O = std::strong_ordering;
static_assert(0 > O::less && 0 < O::greater);
static_assert(0 >= O::less && 0 <= O::greater);
static_assert(!(0 <= O::less) && !(0 >= O::greater));
static_assert((0 <=> O::less) == O::greater);
static_assert((0 <=> O::greater) == O::less);
static_assert((0 <=> O::equivalent) == O::equivalent);
