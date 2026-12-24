/* cf-test
purpose = "Defer child startup until a queued scheduling operation completes"
clauses = ["exec.starts.on", "exec.run.loop.members"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;

struct R {
  using receiver_concept = receiver_tag;
  int *p;
  constexpr void set_value() && noexcept { *p = 42; }
  constexpr void set_value(int x) && noexcept { *p = x; }
  constexpr void set_value(int a, int b) && noexcept { *p = a + b; }
  constexpr void set_error(int x) && noexcept { *p = x; }
  constexpr void set_stopped() && noexcept { *p = 42; }
};
int main() {
  int n = 0;
  run_loop loop;
  auto s = starts_on(loop.get_scheduler(), just(42));
  auto op = connect(std::move(s), R{&n});
  start(op);
  if (n)
    return 1;
  loop.finish();
  loop.run();
  return n;
}
