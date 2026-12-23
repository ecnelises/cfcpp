/* cf-test
purpose = "Use a non-default alignment and an odd multiple of bytes."
clauses = ["mem.poly.allocator.mem","mem.poly.allocator.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  p::polymorphic_allocator<> a;
  auto x = a.allocate_bytes(24, 32);
  a.deallocate_bytes(x, 24, 32);
  return 42;
}
