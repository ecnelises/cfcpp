/* cf-test
purpose = "Reject an allocation obtained from a new-expression."
clauses = ["allocator.members"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <memory>
#include <cstdlib>
int main() {
  auto p = new int;
  std::allocator<int> a;
  a.deallocate(p, 1); // cf-fail
}
