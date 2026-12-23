/* cf-test
purpose = "Reject a uses-allocator value with neither leading nor trailing construction."
clauses = ["allocator.adaptor.members","allocator.uses.construction"]
mode = "diagnose"
code = "E.static_assert"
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
  T(int) {}
};
int main() {
  std::scoped_allocator_adaptor<A<T>, AI> s;
  auto p = s.allocate(1);
  s.construct(p, 42); // cf-fail
  s.destroy(p);
  s.deallocate(p, 1);
  return 1;
}
