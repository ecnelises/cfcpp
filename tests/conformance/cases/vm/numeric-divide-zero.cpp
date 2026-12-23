/* cf-test
purpose = "Reject division by zero even in the saturating variant."
clauses = ["numeric.sat.func"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
int main() {
  int z = 0;
  return std::saturating_div(8, z); // cf-fail
}
