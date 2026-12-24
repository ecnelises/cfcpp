/* cf-test
purpose = "Consume a receiver on each completion channel"
clauses = ["exec.recv.concepts", "exec.set.value", "exec.set.error", "exec.set.stopped"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <type_traits>

namespace ex = std::execution;
struct R {
  using receiver_concept = ex::receiver_tag;
  int *p;
  void set_value(int x) && noexcept { *p += x; }
  void set_error(int x) && noexcept { *p -= x; }
  void set_stopped() && noexcept { ++*p; }
};
static_assert(ex::receiver<R>);
static_assert(!std::is_invocable_v<ex::set_value_t, R &, int>);
static_assert(std::is_invocable_v<ex::set_value_t, R, int>);
int main() {
  int i = 0;
  ex::set_value(R{&i}, 43);
  ex::set_error(R{&i}, 2);
  ex::set_stopped(R{&i});
  return i;
}
