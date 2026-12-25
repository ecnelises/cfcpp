/* cf-test
purpose = "Reject a void predicate for take_while."
clauses = ["range.take.while.overview", "range.take.while.view"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <ranges>
int a[]{1, 2};
auto v = std::views::take_while(a, [](int) {}); // cf-fail
