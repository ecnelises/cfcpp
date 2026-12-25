/* cf-test
purpose = "Reject a delimiter that cannot compare with or convert to the value type."
clauses = ["range.split.overview", "range.split.view"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <ranges>
struct Delimiter {};
int a[]{1, 2};
auto v = std::views::split(a, Delimiter{}); // cf-fail
