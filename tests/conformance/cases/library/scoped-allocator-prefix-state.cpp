/* cf-test
purpose = "Pass state to an allocator-aware leading constructor."
clauses = ["allocator.adaptor.members"]
mode = "run"
result = 42
hosted = true
*/
#include <scoped_allocator>
#include <memory>
template <class T> struct A {
  using value_type = T;
  int id = 0;
  A() = default;
  explicit A(int n) : id(n) {}
  template <class U> A(const A<U> &o) : id(o.id) {}
  T *allocate(std::size_t n) { return std::allocator<T>{}.allocate(n); }
  void deallocate(T *p, std::size_t n) { std::allocator<T>{}.deallocate(p, n); }
  A select_on_container_copy_construction() const { return A{id + 1}; }
  template <class U> bool operator==(const A<U> &a) const { return a.id == id; }
};
using AI = A<int>;
using AL = A<long>;
using SC = std::scoped_allocator_adaptor<AI, AL>;
struct T {
  using allocator_type = AI;
  int n;
  T(std::allocator_arg_t, const AI &a, int v) : n(v + a.id) {}
};
int main() {
  std::scoped_allocator_adaptor<A<T>, AI> s(A<T>{1}, AI{22});
  auto p = s.allocate(1);
  s.construct(p, 20);
  int v = p->n;
  s.destroy(p);
  s.deallocate(p, 1);
  return v;
}
