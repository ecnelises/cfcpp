/* cf-test
purpose = "Check exception specifications and constrained constructor participation."
clauses = ["allocator.adaptor.cnstr","scoped.adaptor.operators"]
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
static_assert(std::is_nothrow_constructible_v<SC, AI, const AL &>);
static_assert(std::is_nothrow_copy_constructible_v<SC>);
static_assert(std::is_nothrow_move_constructible_v<SC>);
static_assert(!std::is_constructible_v<SC, void *, const AL &>);
int main() {
  SC s;
  static_assert(noexcept(s.inner_allocator()));
  static_assert(noexcept(s.outer_allocator()));
  static_assert(noexcept(s == s));
  return 42;
}
