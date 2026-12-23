/* cf-test
purpose = "Check the final strided index without overflowing the index type."
clauses = ["mdspan.sub.overview", "mdspan.sub.extents"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <mdspan>
using namespace std;
constexpr extent_slice s{cw<2>, cw<3>, cw<4>};
auto x = subextents(extents<int, 10>{}, s); // cf-fail
