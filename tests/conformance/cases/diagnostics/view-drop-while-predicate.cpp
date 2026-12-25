/* cf-test
purpose = "Reject a void predicate for drop_while."
clauses = ["range.drop.while.overview", "range.drop.while.view"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <ranges>
int a[]{1, 2};
auto v = std::views::drop_while(a, [](int) {}); // cf-fail
