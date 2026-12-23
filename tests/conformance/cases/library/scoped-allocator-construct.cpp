/* cf-test
purpose = "Construct and destroy a scalar using the outermost allocator."
clauses = ["allocator.adaptor.members"]
mode = "run"
result = 42
hosted = true
*/
#include <scoped_allocator>
#include <memory>
using A = std::allocator<int>;
int main() {
  std::scoped_allocator_adaptor<A> s(A{});
  auto p = s.allocate(1);
  s.construct(p, 42);
  int v = *p;
  s.destroy(p);
  s.deallocate(p, 1);
  return v;
}
