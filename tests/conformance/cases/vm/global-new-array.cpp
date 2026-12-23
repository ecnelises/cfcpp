/* cf-test
purpose = "Reject array delete for scalar storage."
clauses = ["new.delete.single","new.delete.array"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <new>
int main() {
  auto p = ::operator new(16);
  ::operator delete[](p); // cf-fail
}
