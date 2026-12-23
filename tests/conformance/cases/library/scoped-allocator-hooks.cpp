/* cf-test
purpose = "Combine outermost allocator hooks with inner argument injection."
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
int count;
struct X {
  using allocator_type = AI;
  int n;
  X(int v, const AI &a) : n(v + a.id) {}
};
struct B : A<X> {
  template <class T, class... Args> void construct(T *p, Args &&...v) {
    ++count;
    std::construct_at(p, std::forward<Args>(v)...);
  }
  template <class T> void destroy(T *p) {
    ++count;
    std::destroy_at(p);
  }
};
int main() {
  std::scoped_allocator_adaptor<B, AI> s(B{}, AI{20});
  auto p = s.allocate(1);
  s.construct(p, 20);
  int n = p->n;
  s.destroy(p);
  s.deallocate(p, 1);
  return n + count;
}
