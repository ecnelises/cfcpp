/* cf-test
purpose = "Reject deallocation with a different element type."
clauses = ["allocator.members"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <memory>
#include <cstdlib>
int main() {
  std::allocator<int> a;
  auto p = a.allocate(3);
  std::allocator<unsigned> b;
  b.deallocate(reinterpret_cast<unsigned *>(p), 3); // cf-fail
}
