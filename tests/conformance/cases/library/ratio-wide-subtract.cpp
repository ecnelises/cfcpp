/* cf-test
purpose = "Compute a difference with a negative operand and a two-word intermediate."
clauses = ["ratio.arithmetic"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A =
    std::ratio_subtract<ratio<INTMAX_MAX, 15>, ratio<10 - INTMAX_MAX, 10>>;
static_assert(std::is_same_v<A, ratio<INTMAX_MAX - 6, 6>>);
