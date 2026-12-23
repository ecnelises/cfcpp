/* cf-test
purpose = "Recursively nest inner allocator types in the original order."
clauses = ["allocator.adaptor.types"]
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
using S = std::scoped_allocator_adaptor<AI, AL, A<char>>;
using T = S::inner_allocator_type;
using R = T::inner_allocator_type;
static_assert(std::is_same_v<T, std::scoped_allocator_adaptor<AL, A<char>>>);
static_assert(std::is_same_v<R, std::scoped_allocator_adaptor<A<char>>>);
static_assert(std::is_same_v<typename R::inner_allocator_type, R>);
int main() { return 42; }
