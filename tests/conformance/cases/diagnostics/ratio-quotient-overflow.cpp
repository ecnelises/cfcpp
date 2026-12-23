/* cf-test
purpose = "Reject a quotient whose denominator exceeds INTMAX_MAX."
clauses = ["ratio.arithmetic"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using R = std::ratio_divide<ratio<1, INTMAX_MAX>, ratio<2>>; // cf-fail
