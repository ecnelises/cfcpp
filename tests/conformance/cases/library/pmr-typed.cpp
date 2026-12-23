/* cf-test
purpose = "Allocate, construct and destroy objects with a typed allocator."
clauses = ["mem.poly.allocator.mem","mem.poly.allocator.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  p::polymorphic_allocator<int> a;
  auto x = a.allocate(1);
  a.construct(x, 42);
  auto n = *x;
  a.destroy(x);
  a.deallocate(x, 1);
  return n;
}
