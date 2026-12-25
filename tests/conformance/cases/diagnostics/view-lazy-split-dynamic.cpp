/* cf-test
purpose = "One element at runtime is insufficient to make a pattern statically tiny for an input base."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.inner"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
*/
#include <ranges>
#include <sstream>
std::istringstream input("1 2 3");
int a[]{2};
auto bad = std::views::lazy_split(std::views::istream<int>(input), a); // cf-fail
