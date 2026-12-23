/* cf-test
purpose = "Reject a null pointer passed to assume_aligned."
clauses = ["ptr.align"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <memory>
int main() {
  int *ptr = nullptr;
  auto q = std::assume_aligned<4>(ptr); // cf-fail
}
