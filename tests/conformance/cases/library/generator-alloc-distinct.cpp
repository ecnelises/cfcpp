/* cf-test
purpose = "Keep deallocation state local to each allocation of equal size."
clauses = ["coro.generator.promise","dcl.fct.def.coroutine"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
#include <memory>
template <class T> struct Alloc {
  using value_type = T;
  int *calls;
  Alloc(int *p) noexcept : calls(p) {}
  template <class U> Alloc(const Alloc<U> &a) noexcept : calls(a.calls) {}
  T *allocate(std::size_t n) {
    ++calls[0];
    calls[2] = sizeof(T);
    calls[3] = alignof(T);
    return std::allocator<T>{}.allocate(n);
  }
  void deallocate(T *p, std::size_t n) {
    ++calls[1];
    std::allocator<T>{}.deallocate(p, n);
  }
  template <class U> bool operator==(const Alloc<U> &a) const noexcept {
    return calls == a.calls;
  }
};
using A = Alloc<int>;
using G = std::generator<int, void, A>;
int main() {
  int c[4]{}, d[4]{};
  using P = std::generator<int>::promise_type;
  void *p = P::operator new(32, std::allocator_arg, A(c));
  void *q = P::operator new(32, std::allocator_arg, A(d));
  P::operator delete(p, 32);
  if (c[1] != 1 || d[1])
    return 1;
  P::operator delete(q, 32);
  return c[0] == 1 && d[0] == 1 && d[1] == 1 ? 42 : 1;
}
