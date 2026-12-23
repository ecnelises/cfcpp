/* cf-test
purpose = "Select the size and alignment for a type-erased allocator."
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
  int c[4]{};
  using P = std::generator<int>::promise_type;
  void *p = P::operator new(64, std::allocator_arg, A(c), 17);
  P::operator delete(p, 64);
  return c[0] == 1 && c[1] == 1 && c[2] == __STDCPP_DEFAULT_NEW_ALIGNMENT__ &&
                 c[3] == __STDCPP_DEFAULT_NEW_ALIGNMENT__
             ? 42
             : 1;
}
