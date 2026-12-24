/* cf-test
purpose = "Dispatch individual indices in backend order"
clauses = ["exec.par.scheduler", "exec.bulk"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "parallel_backend.hpp"
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  int n = 0;
  auto r = sync_wait(schedule(get_parallel_scheduler()) |
                     bulk_unchunked(par, 4, [&](int i) { n = n * 10 + i; }));
  return r && Backend::kind == 2 && Backend::n == 4 && n == 3210 ? 42 : 1;
}
