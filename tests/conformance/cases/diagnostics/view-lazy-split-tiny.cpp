/* cf-test
purpose = "Reject multi-element patterns on a single-pass base."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.outer.value", "range.lazy.split.inner"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
*/
#include <ranges>
#include <sstream>
std::istringstream input("1 2 3");
int p[]{1, 2};
auto v = std::views::lazy_split(std::views::istream<int>(input), p); // cf-fail
