/* cf-test
purpose = "Signed addition outside the representable range fails constant evaluation."
clauses = ["expr.const","expr.pre"]
mode = "diagnose"
code = "E.constexpr"
*/
#include <climits>
constexpr int bad = INT_MAX + 1; // cf-fail
