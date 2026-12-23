/* cf-test
purpose = "Inject the selected allocator when emplacing an inner container."
clauses = ["allocator.adaptor.members","vector.modifiers"]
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
  S s{A<V>{40}, AI{2}};
  std::vector<V, S> v(s);
  v.emplace_back();
  v[0].push_back(40);
  return v[0].get_allocator().id + v[0][0];
}
