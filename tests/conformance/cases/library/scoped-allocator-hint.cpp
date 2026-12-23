/* cf-test
purpose = "Forward the allocation hint and max_size query to outer traits."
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
int hints;
struct B : AI {
  using AI::allocate;
  int *allocate(std::size_t n, const void *hint) {
    hints = hint ? 42 : 1;
    return AI::allocate(n);
  }
  std::size_t max_size() const noexcept { return 9; }
};
int main() {
  std::scoped_allocator_adaptor<B, AL> s;
  auto p = s.allocate(1, &s);
  s.construct(p, 10);
  s.destroy(p);
  s.deallocate(p, 1);
  return s.max_size() == 9 ? hints : 1;
}
