/* cf-test
purpose = "Keep resources across rebind and select the default on copy construction."
clauses = ["mem.poly.allocator.mem","mem.poly.allocator.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  p::polymorphic_allocator<> a(p::null_memory_resource());
  p::polymorphic_allocator<int> b(a);
  return a == b && b == a && a.resource() == b.resource() &&
                 a != a.select_on_container_copy_construction()
             ? 42
             : 1;
}
