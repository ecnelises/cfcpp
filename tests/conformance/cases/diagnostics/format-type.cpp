/* cf-test
purpose = "An integer cannot be formatted using the string presentation type."
clauses = ["format.fmt.string","format.string.std"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
#include <format>
auto invalid = std::format("{:s}", 42); // cf-fail
