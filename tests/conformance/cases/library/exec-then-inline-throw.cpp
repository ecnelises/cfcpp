/* cf-test
purpose = "Run a possible exception completion on the receiver scheduler."
clauses = ["exec.snd.general", "exec.get.compl.sched", "exec.get.compl.domain", "exec.then"]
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
  auto s = just(42) | then([](int i) { return i; });
  return get_completion_scheduler<set_error_t>(get_env(s),
                                               prop{get_scheduler, q}) == q
             ? 42
             : 0;
}
