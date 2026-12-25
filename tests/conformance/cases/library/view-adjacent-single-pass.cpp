/* cf-test
purpose = "An input-only stream cannot form a pairwise view."
clauses = ["range.adjacent.overview"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <sstream>
std::istringstream input;
auto v = std::views::pairwise(std::views::istream<int>(input)); // cf-fail
