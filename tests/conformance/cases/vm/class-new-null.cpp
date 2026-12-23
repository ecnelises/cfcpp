/* cf-test
purpose = "Trap a null destination for nonallocating placement new."
clauses = ["expr.new","expr.delete"]
mode = "vm-ub"
code = "E.vm.ub.null"
*/
#include <new>
#include <cstdlib>
int main() {
  int *p = nullptr;
  ::new (p) int(3); // cf-fail
  return 42;
}
