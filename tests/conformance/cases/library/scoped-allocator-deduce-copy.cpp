/* cf-test
purpose = "Retain the whole specialization when deducing from an adaptor."
clauses = ["allocator.adaptor","over.match.class.deduct"]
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
  SC s(AI(20), AL(22));
  std::scoped_allocator_adaptor copy(s);
  static_assert(std::is_same_v<decltype(copy), SC>);
  return copy.id + copy.inner_allocator().id;
}
