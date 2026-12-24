/* cf-test
purpose = "Delegate inline delivery to the scheduler in the receiver environment."
clauses = ["exec.snd.general", "exec.get.compl.sched", "exec.get.compl.domain", "exec.continues.on"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
int main() {
  run_loop loop;
  auto q = loop.get_scheduler();
  auto s = continues_on(just(42), inline_scheduler{});
  return get_completion_scheduler<set_value_t>(get_env(s),
                                               prop{get_scheduler, q}) == q
             ? 42
             : 0;
}
