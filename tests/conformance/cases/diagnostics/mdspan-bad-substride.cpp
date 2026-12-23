/* cf-test
purpose = "Reject a static interval with a zero step."
clauses = ["mdspan.sub.helpers", "mdspan.sub.canonical"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <mdspan>
using namespace std;
constexpr range_slice slice{0, 5, cw<0>};
auto x = subextents(extents<int, 6>{}, slice); // cf-fail
