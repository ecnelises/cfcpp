/* cf-test
purpose = "Diagnose reading a default-initialized scalar before assigning a value."
clauses = ["uninitialized.construct.default"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
#include <memory>
int main() {
  auto p = std::allocator<int>{}.allocate(1);
  std::uninitialized_default_construct(p, p + 1);
  int n = *p; // cf-fail
  std::destroy_at(p);
  std::allocator<int>{}.deallocate(p, 1);
  return n;
}
