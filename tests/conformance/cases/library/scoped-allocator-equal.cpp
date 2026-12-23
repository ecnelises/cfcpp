/* cf-test
purpose = "Compare a stateless copy across all three levels."
clauses = ["scoped.adaptor.operators"]
mode = "run"
result = 42
hosted = true
*/
#include <scoped_allocator>
#include <memory>
using A = std::allocator<int>;
using S = std::scoped_allocator_adaptor<A, A, A>;
int main() {
  S s(A{}, A{}, A{});
  auto t = s.select_on_container_copy_construction();
  return t == s ? 42 : 1;
}
