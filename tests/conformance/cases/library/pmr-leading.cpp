/* cf-test
purpose = "Propagate the resource into a uses-allocator object."
clauses = ["mem.poly.allocator.mem","mem.poly.allocator.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
struct X {
  using allocator_type = p::polymorphic_allocator<>;
  int n;
  X(std::allocator_arg_t, allocator_type a, int x) : n(x) {}
};
int main() {
  p::polymorphic_allocator<> a;
  auto x = a.new_object<X>(42);
  int n = x->n;
  a.delete_object(x);
  return n;
}
