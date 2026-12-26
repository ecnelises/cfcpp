/* cf-test
purpose = "Bound shared array subscripts by the declared extent even for a larger allocation."
clauses = ["structure.specifications", "util.smartptr.shared.obs"]
mode = "vm-policy"
code = "E.vm.contract"
years = [26]
*/
#include <memory>
int main() {
  std::shared_ptr<int[2]> p(new int[4]{});
  return p[2]; // cf-fail
}
