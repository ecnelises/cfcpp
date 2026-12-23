/* cf-test
purpose = "Allocate, initialize and delete an int through the object interface."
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
  auto i = a.new_object<int>(42);
  int n = *i;
  a.delete_object(i);
  return n;
}
