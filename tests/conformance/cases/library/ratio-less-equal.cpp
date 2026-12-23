/* cf-test
purpose = "Recognize noncanonical equality using less_equal."
clauses = ["ratio.comparison"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(std::ratio_less_equal<ratio<1>, ratio<2, 2>>::value);
