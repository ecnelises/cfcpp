/* cf-test
purpose = "A wide C string has no narrow formatter."
clauses = ["format.fmt.string", "format.formatter.spec"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
#include <format>

auto s = std::format("{}", L"text"); // cf-fail
