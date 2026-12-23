/* cf-test
purpose = "Use the range tag allocator for the helper coroutine."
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
std::generator<int &> f(int (&data)[2], A a) {
  co_yield std::ranges::elements_of(data, a);
}
int main() {
  int c[4]{};
  int x[] = {19, 20};
  int value = 0;
  for (int n : f(x, A(c)))
    value += n;
  return value == 39 && c[0] == c[1] && c[0] <= 1 ? 42 : 1;
}
