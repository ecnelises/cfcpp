/* cf-test
purpose = "Observe an already stopped token on a worker"
clauses = ["exec.par.scheduler", "exec.parschedrepl.psb"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <stop_token>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  std::inplace_stop_source src;
  src.request_stop();
  auto r = sync_wait(write_env(schedule(get_parallel_scheduler()),
                               prop{std::get_stop_token, src.get_token()}));
  return r ? 1 : 42;
}
