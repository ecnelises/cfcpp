/* cf-test
purpose = "A scalar sequence cannot request the map presentation."
clauses = ["format.range.formatter", "format.fmt.string"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
#include <format>

int numbers[3];
auto s = std::format("{:m}", numbers); // cf-fail
