/* cf-test
purpose = "An uncaught out-of-range exception prevents constant evaluation."
clauses = ["string.access","expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
#include <string>
static_assert(std::string("abc").at(3) == 'a'); // cf-fail
