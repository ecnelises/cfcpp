/* cf-test
purpose = "Read the nested state through a constant adaptor."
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
int main() {
  const SC s(AI(40), AL(2));
  return s.outer_allocator().id + s.inner_allocator().outer_allocator().id;
}
