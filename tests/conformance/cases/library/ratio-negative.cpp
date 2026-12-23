/* cf-test
purpose = "Place a negative denominator sign on the numerator."
clauses = ["ratio.ratio"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = ratio<14, -21>;
static_assert(A::num == -2 && A::den == 3);
