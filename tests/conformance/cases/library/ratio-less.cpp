/* cf-test
purpose = "Compare two positive fractions by numerical value."
clauses = ["ratio.comparison"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(std::ratio_less_v<ratio<2, 5>, ratio<1, 2>>);
