/* cf-test
purpose = "Combine propagation traits with disjunction and equality with conjunction."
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
struct B : AL {
  using propagate_on_container_swap = std::true_type;
  using propagate_on_container_move_assignment = std::true_type;
};
struct C : AI {
  using propagate_on_container_copy_assignment = std::true_type;
};
using S = std::scoped_allocator_adaptor<AI, B, C>;
static_assert(S::propagate_on_container_copy_assignment::value);
static_assert(S::propagate_on_container_move_assignment::value);
static_assert(S::propagate_on_container_swap::value);
static_assert(!S::is_always_equal::value);
int main() { return 42; }
