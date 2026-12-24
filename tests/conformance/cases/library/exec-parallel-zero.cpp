/* cf-test
purpose = "Complete empty work on the pool"
clauses = ["exec.parschedrepl.psb", "exec.bulk"]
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
  int n = 0;
  auto s =
      schedule(get_parallel_scheduler()) | bulk(par, 0, [&](int i) { ++n; });
  return sync_wait(s) && n == 0 ? 42 : 1;
}
