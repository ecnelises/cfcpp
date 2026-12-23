/* cf-test
purpose = "Reject an interior pointer supplied to allocator deallocate."
clauses = ["allocator.members"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <memory>
#include <cstdlib>
int main() {
  std::allocator<int> a;
  auto p = a.allocate(3);
  a.deallocate(p + 1, 2); // cf-fail
}
