/* cf-test
purpose = "Complete a scheduled inline operation synchronously"
clauses = ["exec.inline.scheduler", "exec.schedule"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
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
static_assert(scheduler<inline_scheduler>);
static_assert(std::same_as<
              completion_signatures_of_t<schedule_result_t<inline_scheduler>>,
              completion_signatures<set_value_t()>>);
int main() {
  int n = 0;
  auto op = connect(schedule(inline_scheduler{}), R{&n});
  start(op);
  return n;
}
