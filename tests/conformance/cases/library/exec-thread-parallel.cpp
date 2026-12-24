/* cf-test
purpose = "Run a continuation on a pool worker"
clauses = ["exec.par.scheduler", "exec.parschedrepl.psb"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <thread>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto t = std::this_thread::get_id();
  auto r = sync_wait(schedule(get_parallel_scheduler()) | then([t] {
                       return t == std::this_thread::get_id() ? 0 : 42;
                     }));
  return std::get<0>(*r);
}
