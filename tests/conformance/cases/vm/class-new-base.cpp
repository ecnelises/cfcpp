/* cf-test
purpose = "Require a virtual destructor when deleting through a distinct base type."
clauses = ["expr.new","expr.delete"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <new>
#include <cstdlib>
struct X {
  int x;
};
struct Y : X {
  int y;
};
int main() {
  X *p = new Y;
  delete p; // cf-fail
}
