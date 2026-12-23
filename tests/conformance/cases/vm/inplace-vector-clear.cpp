/* cf-test
purpose = "End each live element lifetime on clear."
clauses = ["inplace.vector.modifiers","inplace.vector.overview"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
years = [26]
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
int main() {
  std::inplace_vector<int, 6> v{0, 42};
  int *p = &v.back();
  v.clear();
  return *p; // cf-fail
}
