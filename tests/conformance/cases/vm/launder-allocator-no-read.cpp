/* cf-test
purpose = "An allocator element remains inactive until construction."
clauses = ["ptr.launder", "allocator.members"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
years = [26]
*/
#include <memory>
#include <new>
int main() {
  std::allocator<int> alloc;
  int* a = alloc.allocate(1);
  auto slot = std::launder(a);
  return *slot; // cf-fail
}
