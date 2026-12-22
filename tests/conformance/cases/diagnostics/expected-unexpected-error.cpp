/* cf-test
purpose = "An unexpected specialization cannot itself be an error type."
clauses = ["expected.object.general"]
mode = "diagnose"
years = [23,26]
code = "E.static_assert"
*/
#include <expected>
std::expected<int, std::unexpected<int>> x(42); // cf-fail
