/* cf-test
purpose = "A cv-qualified type is distinct from the class template specialization."
clauses = ["ratio.general"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(std::ratio_equal_v<const ratio<1>, ratio<1>>); // cf-fail
