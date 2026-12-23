/* cf-test
purpose = "Require a representable absolute denominator before reduction."
clauses = ["ratio.ratio"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
ratio<1, INTMAX_MIN> x; // cf-fail
