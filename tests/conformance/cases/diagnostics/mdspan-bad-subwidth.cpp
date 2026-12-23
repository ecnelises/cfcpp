/* cf-test
purpose = "Constant indices must be representable even on a dynamic axis."
clauses = ["mdspan.sub.helpers"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <mdspan>
using namespace std;
auto x = subextents(dims<1, short>(1), cw<65536>); // cf-fail
