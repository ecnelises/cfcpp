/* cf-test
purpose = "Check absolute operands even when the least common multiple would be zero."
clauses = ["numeric.ops.lcm"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
int main() { return std::lcm(0, std::numeric_limits<int>::min()); } // cf-fail
