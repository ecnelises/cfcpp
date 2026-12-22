/* cf-test
purpose = "Named constants provide their nearest float and double representations."
clauses = ["math.constants"]
mode = "constexpr"
*/
#include <numbers>
static_assert(std::numbers::pi == 0x1.921fb54442d18p+1);
static_assert(std::numbers::pi_v<float> == 0x1.921fb6p+1f);
static_assert(std::numbers::e == 0x1.5bf0a8b145769p+1);
static_assert(std::numbers::sqrt2 == 0x1.6a09e667f3bcdp+0);
static_assert(std::numbers::phi > 1.618 && std::numbers::phi < 1.619);
