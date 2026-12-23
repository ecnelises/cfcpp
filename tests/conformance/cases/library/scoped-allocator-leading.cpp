/* cf-test
purpose = "Pass the inner allocator through the allocator_arg_t constructor."
clauses = ["allocator.adaptor.members","allocator.uses.construction"]
mode = "run"
result = 42
hosted = true
*/
#include <scoped_allocator>
#include <memory>
using A = std::allocator<int>;
struct T {
  using allocator_type = A;
  int i;
  T(std::allocator_arg_t, const A &, int v) : i(v + 2) {}
};
int main() {
  std::scoped_allocator_adaptor<std::allocator<T>, A> s;
  auto p = s.allocate(1);
  s.construct(p, 40);
  int v = p->i;
  s.destroy(p);
  s.deallocate(p, 1);
  return v;
}
