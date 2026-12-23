/* cf-test
purpose = "Trap a least common multiple outside the result type before multiplying."
clauses = ["numeric.ops.lcm"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
int main() {
  int n = std::numeric_limits<int>::max();
  return std::lcm(n, 2); // cf-fail
}
