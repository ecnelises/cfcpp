/* cf-test
purpose = "Use the outermost hooks exactly once through nested adaptors."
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
struct B : AI {
  template <class T, class... Args> void construct(T *p, Args &&...v) {
    count += 20;
    std::construct_at(p, std::forward<Args>(v)...);
  }
  template <class T> void destroy(T *p) {
    count += 22;
    std::destroy_at(p);
  }
};
using Inner = std::scoped_allocator_adaptor<B, AL>;
using S = std::scoped_allocator_adaptor<Inner, AI>;
int main() {
  S s;
  auto p = s.allocate(1);
  s.construct(p, 42);
  s.destroy(p);
  s.deallocate(p, 1);
  return count;
}
