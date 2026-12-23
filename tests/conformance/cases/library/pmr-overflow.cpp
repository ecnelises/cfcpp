/* cf-test
purpose = "Reject product overflow before requesting space from the resource."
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
  try {
    auto i = a.allocate(static_cast<std::size_t>(-1));
  } catch (std::bad_array_new_length &) {
    return 42;
  }
  return 1;
}
