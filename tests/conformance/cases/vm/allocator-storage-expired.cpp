/* cf-test
purpose = "End the lifetime after deallocation even when the underlying arena persists."
clauses = ["allocator.members"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <memory>
#include <cstdlib>
alignas(16) unsigned char storage[64];
void *operator new(std::size_t) { return storage; }
void operator delete(void *) noexcept {}
int main() {
  std::allocator<int> a;
  auto p = a.allocate(1);
  std::construct_at(p, 4);
  a.deallocate(p, 1);
  return *p; // cf-fail
}
