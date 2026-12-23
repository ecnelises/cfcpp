/* cf-test
purpose = "Normalize a zero numerator to the ratio zero over one."
clauses = ["ratio.ratio"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using Z = ratio<0, -5>;
static_assert(std::is_same_v<Z::type, ratio<0>>);
