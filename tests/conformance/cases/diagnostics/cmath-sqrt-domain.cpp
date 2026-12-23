/* cf-test
purpose = "Reject a square-root domain error during constant evaluation."
clauses = ["cmath.syn", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <cmath>
constexpr double value = std::sqrt(-1.0); // cf-fail
