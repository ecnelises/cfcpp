/* cf-test
purpose = "Reject a specialization with zero denominator."
clauses = ["ratio.ratio"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
ratio<5, 0> x; // cf-fail
