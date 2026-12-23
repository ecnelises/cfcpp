/* cf-test
purpose = "Expand separate constructor tuples for the two allocator-aware members."
clauses = ["allocator.adaptor.members","allocator.uses.construction"]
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
struct X {
  using allocator_type = AI;
  int n;
  X(int a, int b, const AI &c) : n(a + b + c.id) {}
};
using P = std::pair<X, X>;
int main() {
  std::scoped_allocator_adaptor<A<P>, AI> s(A<P>{}, AI{10});
  auto p = s.allocate(1);
  s.construct(p, std::piecewise_construct, std::make_tuple(4, 7),
              std::make_tuple(5, 6));
  int n = p->first.n + p->second.n;
  s.destroy(p);
  s.deallocate(p, 1);
  return n;
}
