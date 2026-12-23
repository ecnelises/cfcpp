/* cf-test
purpose = "Default the denominator to one."
clauses = ["ratio.ratio"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using R = ratio<42>;
static_assert(R::num == 42 && R::den == 1);
