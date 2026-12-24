/* cf-test
purpose = "Drain work enqueued before finish"
clauses = ["exec.run.loop.members"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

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
  run_loop loop;
  int n = 0;
  auto op = connect(schedule(loop.get_scheduler()), R{&n});
  start(op);
  if (n)
    return 0;
  loop.finish();
  loop.run();
  return n;
}
