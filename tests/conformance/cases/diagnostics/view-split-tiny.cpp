/* cf-test
purpose = "Reject multi-element patterns on a single-pass C++20 split range."
clauses = ["range.split.overview", "range.split.view", "range.split.outer"]
mode = "diagnose"
code = "E.overload.none"
years = [20]
*/
#include <ranges>
#include <sstream>
std::istringstream input("1 2 3");
int p[]{1, 2};
auto v = std::views::split(std::views::istream<int>(input), p); // cf-fail
