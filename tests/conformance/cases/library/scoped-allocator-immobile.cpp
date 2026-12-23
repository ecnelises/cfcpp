/* cf-test
purpose = "Construct an immobile allocator-aware value directly in its destination."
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
struct X {
  using allocator_type = AI;
  int n;
  X(std::allocator_arg_t, const AI &a, int i) : n(i + a.id) {}
  X(const X &) = delete;
  X(X &&) = delete;
};
int main() {
  std::scoped_allocator_adaptor<A<X>, AI> s(A<X>{}, AI{2});
  auto p = s.allocate(1);
  s.construct(p, 40);
  auto n = p->n;
  s.destroy(p);
  s.deallocate(p, 1);
  return n;
}
