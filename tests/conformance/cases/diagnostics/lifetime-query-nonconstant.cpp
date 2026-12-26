/* cf-test
purpose = "A lifetime query cannot inspect a static object that is not usable in constant expressions."
clauses = ["meta.const.eval", "expr.const.core"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <type_traits>
int global = 1;
static_assert(std::is_within_lifetime(&global)); // cf-fail
