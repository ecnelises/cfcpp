/* cf-test
purpose = "Complete a schedule operation on the default backend"
clauses = ["exec.par.scheduler", "exec.parschedrepl.psb"]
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
  auto s = get_parallel_scheduler();
  auto r = sync_wait(schedule(s));
  return r ? 42 : 1;
}
