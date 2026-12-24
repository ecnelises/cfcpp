/* cf-test
purpose = "Report the selected loop for a saved error."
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
  auto sch = loop.get_scheduler();
  auto s = continues_on(just_error(42), sch);
  return get_completion_scheduler<set_error_t>(get_env(s), env<>{}) == sch ? 42
                                                                           : 0;
}
