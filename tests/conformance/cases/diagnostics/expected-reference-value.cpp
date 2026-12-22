/* cf-test
purpose = "A result value cannot have reference type."
clauses = ["expected.object.general"]
mode = "diagnose"
years = [23,26]
code = "E.static_assert"
*/
#include <expected>
std::expected<int &, int> x(std::unexpect, 42); // cf-fail
