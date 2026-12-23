/* cf-test
purpose = "A zero-capacity container cannot be popped."
clauses = ["inplace.vector.modifiers","inplace.vector.overview"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
int main() {
  std::inplace_vector<int, 0> v;
  v.pop_back(); // cf-fail
  return 0;
}
