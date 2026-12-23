/* cf-test
purpose = "Trap an absolute operand outside the signed common type."
clauses = ["numeric.ops.gcd"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
int main() { return std::gcd(std::numeric_limits<int>::min(), 2); } // cf-fail
