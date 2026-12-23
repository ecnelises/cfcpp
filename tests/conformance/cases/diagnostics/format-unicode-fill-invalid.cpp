/* cf-test
purpose = "Reject an ill-formed UTF-8 fill character."
clauses = ["format.string.std", "format.fmt.string"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
#include <format>
auto s = std::format("{:\x80>2}", "x"); // cf-fail
