/* cf-test
purpose = "Reject a constant collapsing index equal to the static bound."
clauses = ["mdspan.sub.canonical", "mdspan.sub.overview"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <mdspan>
using namespace std;
auto x = subextents(extents<int, 3>{}, cw<3>); // cf-fail
