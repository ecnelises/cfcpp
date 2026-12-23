/* cf-test
purpose = "Require spare capacity before unchecked insertion."
clauses = ["inplace.vector.modifiers","inplace.vector.overview"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
int main() {
  std::inplace_vector<int, 1> v{42};
  v.unchecked_push_back(7); // cf-fail
  return 0;
}
