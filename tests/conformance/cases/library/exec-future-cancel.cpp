/* cf-test
purpose = "Keep a cancelled producer alive until the queued operation completes"
clauses = ["exec.spawn.future", "exec.async.ops"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <memory>
#include <stop_token>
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
struct Receiver {
  using receiver_concept = receiver_tag;
  std::inplace_stop_token token;
  int *n;
  auto get_env() const noexcept { return prop{std::get_stop_token, token}; }
  void set_value(int x) && noexcept { *n = x; }
  void set_stopped() && noexcept { *n = 42; }
};
int main() {
  Counts c;
  simple_counting_scope s;
  std::inplace_stop_source stop;
  run_loop l;
  int n = 0;
  auto f = spawn_future(schedule(l.get_scheduler()) |
                            then([]() noexcept { return 1; }),
                        s.get_token(), prop{std::get_allocator, Alloc<int>(c)});
  auto op = connect(std::move(f), Receiver{stop.get_token(), &n});
  start(op);
  stop.request_stop();
  if (n != 42 || c.live != 1)
    return 1;
  l.finish();
  l.run();
  sync_wait(s.join());
  return c.live ? 0 : n;
}
