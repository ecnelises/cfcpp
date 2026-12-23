/* cf-test
purpose = "Reject delete expressions for allocator storage."
clauses = ["allocator.members"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <memory>
#include <cstdlib>
int main() {
  std::allocator<int> a;
  auto p = a.allocate(1);
  std::construct_at(p, 2);
  delete p; // cf-fail
}
