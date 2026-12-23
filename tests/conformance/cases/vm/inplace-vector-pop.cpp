/* cf-test
purpose = "A pointer into a popped slot no longer denotes a live object."
clauses = ["inplace.vector.modifiers","inplace.vector.overview"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
years = [26]
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
int main() {
  std::inplace_vector<int, 3> v{42};
  int *p = v.data();
  v.pop_back();
  return *p; // cf-fail
}
