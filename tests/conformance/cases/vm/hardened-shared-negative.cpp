/* cf-test
purpose = "Reject a negative index even for a shared array of unknown bound."
clauses = ["structure.specifications", "util.smartptr.shared.obs"]
mode = "vm-policy"
code = "E.vm.contract"
years = [26]
*/
#include <memory>
int main() {
  std::shared_ptr<int[]> p(new int[2]{});
  return p[-1]; // cf-fail
}
