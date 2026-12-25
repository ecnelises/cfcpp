/* cf-test
purpose = "An inner range has to support restarting after exhaustion."
clauses = ["range.cartesian.view", "range.cartesian.overview"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_cartesian_product = 202207 }
*/
#include <ranges>
#include <sstream>
std::istringstream input;
auto one = std::views::single(3);
auto bad = std::views::cartesian_product(one, std::views::istream<int>(input)); // cf-fail
