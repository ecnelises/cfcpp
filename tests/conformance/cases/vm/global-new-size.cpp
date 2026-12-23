/* cf-test
purpose = "Check the size passed to sized delete."
clauses = ["new.delete.single","new.delete.array"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <new>
int main() {
  auto p = ::operator new(16);
  ::operator delete(p, std::size_t(8)); // cf-fail
}
