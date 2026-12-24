/* cf-test
purpose = "Wrap the inline scheduler and complete a schedule operation"
clauses = ["exec.task.scheduler"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
static_assert(scheduler<task_scheduler>);
int main() {
  task_scheduler s(inline_scheduler{});
  auto r = sync_wait(schedule(s));
  return r ? 42 : 1;
}
