/* cf-test
purpose = "Use the delivery loop for an exception in subsequent work."
clauses = ["exec.snd.general", "exec.get.compl.sched", "exec.get.compl.domain", "exec.then", "exec.continues.on"]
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
  auto s = continues_on(just(42), q) | then([](int x) { return x; });
  return get_completion_scheduler<set_error_t>(get_env(s), env<>{}) == q ? 42
                                                                         : 0;
}
