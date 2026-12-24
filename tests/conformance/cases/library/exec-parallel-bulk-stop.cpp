/* cf-test
purpose = "Forward a stopped chunked operation"
clauses = ["exec.par.scheduler", "exec.parschedrepl.psb"]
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
  Backend::mode = 3;
  auto r = sync_wait(schedule(get_parallel_scheduler()) |
                     bulk(par, 4, [](int) noexcept {}));
  return !r && Backend::kind == 1 ? 42 : 1;
}
