/* cf-test
purpose = "Recover the parallel scheduler and its completion domain"
clauses = ["exec.par.scheduler", "exec.get.compl.sched"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
int main() {
  auto s = get_parallel_scheduler();
  auto e = get_env(schedule(s));
  static_assert(std::same_as<decltype(get_domain(s)),
                             decltype(get_completion_domain<>(e))>);
  return s == get_completion_scheduler<set_value_t>(e) ? 42 : 1;
}
