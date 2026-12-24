/* cf-test
purpose = "Allocate a member coroutine frame through an allocator argument"
clauses = ["task.promise"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <memory>
#include <tuple>
#include <utility>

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
struct Member {
  task<int> f(std::allocator_arg_t, Alloc<int> a) { co_return 42; }
};
int main() {
  Counts c;
  Member m;
  auto t = m.f(std::allocator_arg, Alloc<int>(c));
  if (c.live != 1)
    return 1;
  auto r = sync_wait(std::move(t));
  return c.live ? 2 : std::get<0>(*r);
}
