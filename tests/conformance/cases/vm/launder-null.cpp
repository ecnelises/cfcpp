/* cf-test
purpose = "Reject a null pointer without requiring a later dereference."
clauses = ["ptr.launder", "basic.life"]
mode = "vm-ub"
code = "E.vm.ub.null"
*/
#include <new>
int main() {
  int* p = nullptr;
  (void)std::launder(p); // cf-fail
}
