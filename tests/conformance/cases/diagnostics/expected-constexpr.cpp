/* cf-test
purpose = "A failed result cannot be dereferenced in a constant expression."
clauses = ["expr.const","expected.object.obs"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
#include <expected>
static_assert(*std::expected<int, int>(std::unexpect, 2) == 2); // cf-fail
