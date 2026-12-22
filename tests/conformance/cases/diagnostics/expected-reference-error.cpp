/* cf-test
purpose = "A reference is an invalid error type."
clauses = ["expected.object.general"]
mode = "diagnose"
years = [23,26]
code = "E.static_assert"
*/
#include <expected>
std::expected<int, int &> invalid; // cf-fail
