/* cf-test
purpose = "Compare fractions with different signs without signed overflow."
clauses = ["ratio.comparison"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(std::ratio_greater_equal_v<ratio<1>, ratio<-INTMAX_MAX>>);
