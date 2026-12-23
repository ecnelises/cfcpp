/* cf-test
purpose = "Reject a second deallocation of the same address."
clauses = ["new.delete.single","new.delete.array"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <new>
int main() {
  auto p = ::operator new(16);
  ::operator delete(p);
  ::operator delete(p); // cf-fail
}
