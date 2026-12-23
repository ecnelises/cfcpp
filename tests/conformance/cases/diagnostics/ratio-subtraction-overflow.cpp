/* cf-test
purpose = "Diagnose a difference below the most negative representable numerator."
clauses = ["ratio.arithmetic"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using R = std::ratio_subtract<ratio<-INTMAX_MAX>, ratio<2>>; // cf-fail
