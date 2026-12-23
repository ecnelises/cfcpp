/* cf-test
purpose = "Reversing a literal zero comparison inverts the partial ordering category and every strict inequality."
clauses = ["cmp.partialord"]
mode = "constexpr"
*/
#include <compare>
using O = std::partial_ordering;
static_assert(0 > O::less && 0 < O::greater);
static_assert(0 >= O::less && 0 <= O::greater);
static_assert(!(0 <= O::less) && !(0 >= O::greater));
static_assert((0 <=> O::less) == O::greater);
static_assert((0 <=> O::greater) == O::less);
static_assert((0 <=> O::equivalent) == O::equivalent);
static_assert((0 <=> O::unordered) == O::unordered);
static_assert(!(0 < O::unordered) && !(0 > O::unordered));
static_assert(!(0 <= O::unordered) && !(0 >= O::unordered));
