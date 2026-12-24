/* cf-test
purpose = "Preserve a loop scheduler across error recovery and continuation."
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
  auto s = continues_on(just_error(6), q) |
           upon_error([](int x) noexcept { return x; }) |
           then([](int x) noexcept { return x * 7; });
  return get_completion_scheduler<set_value_t>(get_env(s), env<>{}) == q ? 42
                                                                         : 0;
}
