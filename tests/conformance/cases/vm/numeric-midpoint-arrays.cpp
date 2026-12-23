/* cf-test
purpose = "Do not compute a midpoint across distinct arrays."
clauses = ["numeric.ops.midpoint"]
mode = "vm-ub"
code = "E.vm.ub.pointer-difference"
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
int main() {
  int x = 0, y = 0;
  return *std::midpoint(&x, &y); // cf-fail
}
