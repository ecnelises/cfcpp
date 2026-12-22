/* cf-test
purpose = "A scoped enumeration compares using its underlying type."
clauses = ["expr.spaceship"]
mode = "constexpr"
*/
#include <compare>
enum class Sign : int { negative=-1, zero=0 };
static_assert((Sign::negative <=> Sign::zero) == std::strong_ordering::less);
