/* cf-test
purpose = "Check the requested element count during deallocation."
clauses = ["allocator.members"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <memory>
#include <cstdlib>
int main() {
  std::allocator<int> a;
  auto p = a.allocate(2);
  a.deallocate(p, 1); // cf-fail
}
