/* cf-test
purpose = "Select the allocator from the receiver environment"
clauses = ["task.promise"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <cstddef>
#include <execution>
#include <memory>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct Counts {
  int live = 0;
  int made = 0;
};
template <class T> struct Alloc {
  using value_type = T;
  Counts *counts;
  explicit Alloc(Counts &c) noexcept : counts(&c) {}
  template <class U> Alloc(const Alloc<U> &a) noexcept : counts(a.counts) {}
  T *allocate(std::size_t n) {
    auto p = std::allocator<T>{}.allocate(n);
    ++counts->made;
    ++counts->live;
    return p;
  }
  void deallocate(T *p, std::size_t n) noexcept {
    --counts->live;
    std::allocator<T>{}.deallocate(p, n);
  }
  template <class U> bool operator==(const Alloc<U> &a) const noexcept {
    return counts == a.counts;
  }
};
struct E {
  using allocator_type = Alloc<std::byte>;
};
task<int, E> f(std::allocator_arg_t, Alloc<int> a) {
  auto own = co_await read_env(std::get_allocator);
  co_return own == a ? 42 : 1;
}
int main() {
  Counts c;
  auto a = Alloc<int>(c);
  auto r = sync_wait(
      write_env(f(std::allocator_arg, a), prop{std::get_allocator, a}));
  return c.live ? 2 : std::get<0>(*r);
}
