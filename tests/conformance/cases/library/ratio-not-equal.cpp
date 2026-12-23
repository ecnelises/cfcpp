/* cf-test
purpose = "Negate equality of normalized ratio values."
clauses = ["ratio.comparison"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(!std::ratio_not_equal_v<ratio<10, 15>, ratio<2, 3>>);
