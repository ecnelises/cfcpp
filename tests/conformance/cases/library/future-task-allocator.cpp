/* cf-test
purpose = "Use the supplied allocator for both the initial state and the state after reset."
clauses = ["futures.task", "futures.task.members"]
mode = "run"
result = 42
years = [26]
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
int main() {
  int n = 0;
  {
    std::packaged_task<int(int)> task(std::allocator_arg, Pool<int>{},
                                      [](int n) { return n + 1; });
    auto f = task.get_future();
    task(19);
    task.reset();
    if (active < 2)
      return 2;
    auto g = task.get_future();
    task(21);
    n = f.get() + g.get();
  }
  return active == 0 ? n : 0;
}
