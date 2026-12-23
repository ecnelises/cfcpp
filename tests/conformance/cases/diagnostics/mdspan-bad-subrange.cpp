/* cf-test
purpose = "Constant evaluation rejects a dynamic endpoint beyond the original shape."
clauses = ["mdspan.sub.canonical", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <mdspan>
using namespace std;
constexpr auto bad = subextents(dims<1>(5), pair{3, 6}); // cf-fail
