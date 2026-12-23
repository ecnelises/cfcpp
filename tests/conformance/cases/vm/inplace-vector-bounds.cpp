/* cf-test
purpose = "Trap an index equal to size even when there is spare capacity."
clauses = ["inplace.vector.modifiers","inplace.vector.overview"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
int main() {
  std::inplace_vector<int, 8> v{42};
  return v[1]; // cf-fail
}
