/* cf-test
purpose = "Allocate and release eager work with the supplied allocator"
clauses = ["exec.spawn", "exec.get.allocator"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <memory>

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
int main() {
  Counts c;
  simple_counting_scope s;
  spawn(just(), s.get_token(), prop{std::get_allocator, Alloc<int>(c)});
  sync_wait(s.join());
  return c.made == 1 && c.live == 0 ? 42 : 0;
}
