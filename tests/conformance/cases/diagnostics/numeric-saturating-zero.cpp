/* cf-test
purpose = "A division violating the precondition is not a constant expression."
clauses = ["numeric.sat.func","expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
constexpr int k = std::saturating_div(4, 0); // cf-fail
int main() { return k; }
