/* cf-test
purpose = "Terminate inner_allocator recursion at the final allocator."
clauses = ["allocator.adaptor.members"]
mode = "run"
result = 42
hosted = true
*/
#include <scoped_allocator>
#include <memory>
using A = std::allocator<int>;
using B = std::allocator<long>;
using S = std::scoped_allocator_adaptor<A, B>;
int main() {
  S s;
  auto &a = s.inner_allocator();
  return (&a == &a.inner_allocator()) ? 42 : 1;
}
