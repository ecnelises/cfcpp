/* cf-test
purpose = "Allocate and release the shared state using the supplied allocator."
clauses = ["futures.promise", "futures.unique.future", "allocator.uses.trait"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <memory>
int active = 0;
template <class T> struct Pool {
  using value_type = T;
  Pool() = default;
  template <class U> Pool(const Pool<U> &) {}
  T *allocate(std::size_t n) {
    ++active;
    return std::allocator<T>().allocate(n);
  }
  void deallocate(T *p, std::size_t n) {
    --active;
    std::allocator<T>().deallocate(p, n);
  }
};
#if __cplusplus < 202603L
static_assert(std::uses_allocator_v<std::promise<int>, Pool<int>>);
#else
static_assert(!std::uses_allocator_v<std::promise<int>, Pool<int>>);
#endif
int main() {
  int n = 0;
  {
    std::promise<int> p(std::allocator_arg, Pool<int>{});
    auto f = p.get_future();
    p.set_value(42);
    if (active == 0)
      return 1;
    n = f.get();
  }
  return active ? 2 : n;
}
