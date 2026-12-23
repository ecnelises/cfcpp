/* cf-test
purpose = "Compare zero with the smallest positive representable unit fraction."
clauses = ["ratio.comparison"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(std::ratio_less_v<ratio<0>, ratio<1, INTMAX_MAX>>);
