/* cf-test
purpose = "Reverse the neighboring fraction comparison for two negatives."
clauses = ["ratio.comparison"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(std::ratio_less_v<ratio<1 - INTMAX_MAX, INTMAX_MAX>,
                                ratio<2 - INTMAX_MAX, INTMAX_MAX - 1>>);
