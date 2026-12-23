/* cf-test
purpose = "Detect missing alignment on a deallocation."
clauses = ["new.delete.single","new.delete.array"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <new>
int main() {
  auto p = ::operator new(16, std::align_val_t(64));
  ::operator delete(p); // cf-fail
}
