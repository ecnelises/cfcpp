/* cf-test
purpose = "Reject a volatile-qualified argument to ratio multiplication."
clauses = ["ratio.general"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using R = std::ratio_multiply<ratio<1>, volatile ratio<1>>; // cf-fail
