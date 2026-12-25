/* cf-test
purpose = "Reject a pointer to released storage."
clauses = ["ptr.launder", "basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
int main() {
  auto p = new int(42);
  delete p;
  (void)std::launder(p); // cf-fail
}
