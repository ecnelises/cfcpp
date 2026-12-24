/* cf-test
purpose = "Enable completion queries when the receiver supplies a scheduler."
clauses = ["exec.snd.general", "exec.get.compl.sched", "exec.get.compl.domain", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
int main() {
  run_loop l;
  auto q = l.get_scheduler();
  auto s = read_env(get_scheduler) | then([](auto) { return 42; });
  return get_completion_scheduler<set_value_t>(get_env(s),
                                               prop{get_scheduler, q}) == q
             ? 42
             : 0;
}
