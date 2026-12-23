/* cf-test
purpose = "Pass leading allocator arguments and a value through erased allocation."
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
std::generator<int> f(std::allocator_arg_t, A a, int n) { co_yield n; }
int main() {
  int c[4]{};
  int value = 0;
  {
    auto x = f(std::allocator_arg, A(c), 39);
    value = *x.begin();
  }
  return value == 39 && c[0] == c[1] && c[0] <= 1 ? 42 : 1;
}
