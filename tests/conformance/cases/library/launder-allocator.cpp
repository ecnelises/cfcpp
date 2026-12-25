/* cf-test
purpose = "C++26 admits an element of an allocated array before construction."
clauses = ["ptr.launder", "allocator.members", "specialized.construct"]
mode = "run"
[cxx20]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
[cxx23]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
[cxx26]
result = 42
hosted = true
*/
#include <memory>
#include <new>
struct X { int n; };
int main() {
  std::allocator<X> alloc;
  X* a = alloc.allocate(2);
  auto slot = std::launder(a + 1); // cf-fail
  std::construct_at(slot, X{42});
  int n = slot->n;
  std::destroy_at(slot);
  alloc.deallocate(a, 2);
  return n;
}
