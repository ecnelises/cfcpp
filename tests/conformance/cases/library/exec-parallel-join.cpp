/* cf-test
purpose = "Join results scheduled on the same pool"
clauses = ["exec.par.scheduler", "exec.when.all"]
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
  auto a = get_parallel_scheduler();
  auto f = [&] { return schedule(a) | then([] { return 21; }); };
  auto r = sync_wait(when_all(f(), f()));
  auto [x, y] = *r;
  return x + y;
}
