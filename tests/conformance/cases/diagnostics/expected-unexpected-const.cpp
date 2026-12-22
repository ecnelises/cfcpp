/* cf-test
purpose = "Unexpected rejects cv-qualified error types."
clauses = ["expected.un.general"]
mode = "diagnose"
years = [23,26]
code = "E.static_assert"
*/
#include <expected>
std::unexpected<const int> e(1); // cf-fail
