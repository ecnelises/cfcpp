/* cf-test
purpose = "Disallow erasing the past-the-end position."
clauses = ["inplace.vector.modifiers","inplace.vector.overview"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
int main() {
  std::inplace_vector<int, 3> v{1, 42};
  v.erase(v.end()); // cf-fail
  return 0;
}
