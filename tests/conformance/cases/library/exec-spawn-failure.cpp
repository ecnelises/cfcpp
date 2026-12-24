/* cf-test
purpose = "Deallocate eager work after connection fails"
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
struct Op {
  using operation_state_concept = operation_state_tag;
  void start() noexcept {}
};
struct Thrower {
  using sender_concept = sender_tag;
  template <class> static consteval auto get_completion_signatures() {
    return completion_signatures<set_value_t()>{};
  }
  template <class R> Op connect(R) { throw 42; }
};
int main() {
  Counts c;
  simple_counting_scope s;
  try {
    spawn(Thrower{}, s.get_token(), prop{std::get_allocator, Alloc<int>(c)});
  } catch (int n) {
    return c.live ? 0 : n;
  }
  return 0;
}
