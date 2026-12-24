/* cf-test
purpose = "Use the supplied allocator for scheduler ownership"
clauses = ["exec.task.scheduler"]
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
  Counts counts;
  {
    task_scheduler s(inline_scheduler{}, Alloc<int>(counts));
    if (counts.live != 1 || !sync_wait(schedule(s)))
      return 1;
  }
  return counts.live ? 0 : 42;
}
