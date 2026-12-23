/* cf-test
purpose = "Keep square root outside the constexpr interfaces before C++26."
clauses = ["cmath.syn", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [20, 23]
*/
#include <cmath>
constexpr double value = std::sqrt(4.0); // cf-fail
