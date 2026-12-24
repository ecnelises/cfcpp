/* cf-test
purpose = "Retain the loop scheduler as the value completion scheduler"
clauses = ["exec.run.loop.types", "exec.get.compl.sched"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using L = decltype(std::declval<run_loop &>().get_scheduler());
static_assert(scheduler<L>);
static_assert(!sends_stopped<schedule_result_t<L>>);
int main() {
  run_loop l;
  auto sch = l.get_scheduler();
  return get_completion_scheduler<set_value_t>(get_env(schedule(sch))) == sch
             ? 42
             : 1;
}
