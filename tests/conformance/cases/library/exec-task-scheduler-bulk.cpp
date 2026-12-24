/* cf-test
purpose = "Run a bulk operation through a wrapped scheduler"
clauses = ["exec.task.scheduler", "exec.bulk"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s = task_scheduler(inline_scheduler{});
  int n = 0;
  auto r = sync_wait(schedule(s) | bulk(par, 7, [&](int i) { n += 2 * i; }));
  return r ? n : 0;
}
