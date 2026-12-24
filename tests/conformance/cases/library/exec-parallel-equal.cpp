/* cf-test
purpose = "Check the default backend identity and parallel progress"
clauses = ["exec.par.scheduler"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
static_assert(scheduler<parallel_scheduler>);
int main() {
  auto s = get_parallel_scheduler();
  return s == get_parallel_scheduler() &&
                 get_forward_progress_guarantee(s) ==
                     forward_progress_guarantee::parallel
             ? 42
             : 0;
}
