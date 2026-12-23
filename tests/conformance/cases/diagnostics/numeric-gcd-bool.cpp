/* cf-test
purpose = "Reject a bool argument to gcd even for an integral common type."
clauses = ["numeric.ops.gcd"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
int main() { return std::gcd(false, 3); } // cf-fail
