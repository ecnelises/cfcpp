/* cf-test
purpose = "Avoid multiplying two copies of the largest positive denominator."
clauses = ["ratio.arithmetic"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = std::ratio_add<ratio<1, INTMAX_MAX>, ratio<1, INTMAX_MAX>>;
static_assert(std::is_same_v<A, ratio<2, INTMAX_MAX>>);
