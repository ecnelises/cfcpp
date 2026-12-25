/* cf-test
purpose = "Reject a join call on a one-dimensional array."
clauses = ["range.join.overview", "range.join.view"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <ranges>
int a[]{1, 2};
auto v = std::views::join(a); // cf-fail
