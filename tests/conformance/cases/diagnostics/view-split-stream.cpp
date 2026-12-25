/* cf-test
purpose = "A split view with contiguous fields must reject an input stream."
clauses = ["range.split.overview", "range.split.view", "range.split.iterator"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
*/
#include <ranges>
#include <sstream>
std::istringstream input("1 2 3");
auto bad = std::views::split(std::views::istream<int>(input), 2); // cf-fail
