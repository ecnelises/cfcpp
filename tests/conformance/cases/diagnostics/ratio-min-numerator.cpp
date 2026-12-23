/* cf-test
purpose = "Require a representable absolute numerator before reduction."
clauses = ["ratio.ratio"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
ratio<INTMAX_MIN, 5> x; // cf-fail
