/* cf-test
purpose = "An explicit destructor can end the lifetime without releasing storage."
clauses = ["ptr.launder", "basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct X { int n; };
int main() {
  X obj{42};
  X* p = &obj;
  obj.~X();
  (void)std::launder(p); // cf-fail
}
