/* cf-test
purpose = "Reject an incompatible scalar object at a valid storage address."
clauses = ["ptr.launder", "basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
int main() {
  int n = 42;
  (void)std::launder(reinterpret_cast<float*>(&n)); // cf-fail
}
