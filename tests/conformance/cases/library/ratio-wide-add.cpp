/* cf-test
purpose = "Cancel a common divisor from a sum larger than one full unsigned word."
clauses = ["ratio.arithmetic"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = std::ratio_add<ratio<INTMAX_MAX, 15>, ratio<INTMAX_MAX - 10, 10>>;
static_assert(std::is_same_v<A, ratio<INTMAX_MAX - 6, 6>>);
