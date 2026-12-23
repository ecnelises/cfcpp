/* cf-test
purpose = "Require the queried pointer to denote an object."
clauses = ["ptr.align"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <memory>
int main() {
  int *ptr = nullptr;
  return std::is_sufficiently_aligned<4>(ptr); // cf-fail
}
