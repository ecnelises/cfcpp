/* cf-test
purpose = "Return the adaptor itself as the innermost allocator."
clauses = ["allocator.adaptor.members"]
mode = "run"
result = 42
hosted = true
*/
#include <scoped_allocator>
#include <memory>
using A = std::allocator<int>;
int main() {
  std::scoped_allocator_adaptor<A> s;
  return &s.inner_allocator() == &s &&
                 &s.outer_allocator() == static_cast<A *>(&s)
             ? 42
             : 1;
}
