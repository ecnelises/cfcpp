/* cf-test
purpose = "String presentation cannot include a range element format."
clauses = ["format.range.formatter", "format.fmt.string"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
#include <format>

#include <array>
std::array<char, 3> v;
auto s = std::format("{:s:}", v); // cf-fail
