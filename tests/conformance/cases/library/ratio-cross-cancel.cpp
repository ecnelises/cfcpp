/* cf-test
purpose = "Cancel inverse factors before forming a potentially overflowing product."
clauses = ["ratio.arithmetic"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = std::ratio_multiply<ratio<INTMAX_MAX, INTMAX_MAX - 2>,
                              ratio<INTMAX_MAX - 2, INTMAX_MAX>>;
static_assert(std::is_same_v<A, ratio<1>>);
