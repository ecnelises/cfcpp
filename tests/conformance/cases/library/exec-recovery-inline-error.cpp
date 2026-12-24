/* cf-test
purpose = "Use the receiver scheduler for recovered inline errors."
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
  auto e = prop{get_scheduler, q};
  auto s = just_error(6) | upon_error([](int x) noexcept { return x * 7; });
  return get_completion_scheduler<set_value_t>(get_env(s), e) == q ? 42 : 0;
}
