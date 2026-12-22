/* cf-test
purpose = "A checked format string cannot combine automatic and manual argument identifiers."
clauses = ["format.fmt.string","format.string.general"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
#include <format>
auto invalid = std::format("{0} {}", 1, 2); // cf-fail
