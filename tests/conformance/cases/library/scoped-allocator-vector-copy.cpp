/* cf-test
purpose = "Use the destination inner allocator when copying a nested vector."
clauses = ["allocator.adaptor.members","vector.cons"]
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
#include <vector>
using V = std::vector<int, AI>;
using S = std::scoped_allocator_adaptor<A<V>, AI>;
int main() {
  S s{A<V>{19}, AI{21}};
  std::vector<V, S> v(s);
  v.emplace_back();
  auto z = v;
  return z.get_allocator().id + z[0].get_allocator().id;
}
