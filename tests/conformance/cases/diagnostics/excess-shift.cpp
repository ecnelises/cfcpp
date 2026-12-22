/* cf-test
purpose = "The shift count must be less than the width of the promoted left operand."
clauses = ["expr.const","expr.shift"]
mode = "diagnose"
code = "E.constexpr"
*/
#include <climits>
constexpr unsigned bad = 1u << (sizeof(unsigned) * CHAR_BIT); // cf-fail
