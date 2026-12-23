/* cf-test
purpose = "Select the new state of each allocator exactly once."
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
  std::scoped_allocator_adaptor<AI, AL, A<char>> s(AI(10), AL(20), A<char>(9));
  auto r =
      std::allocator_traits<decltype(s)>::select_on_container_copy_construction(
          s);
  return r.id + r.inner_allocator().id +
         r.inner_allocator().inner_allocator().id;
}
