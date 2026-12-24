/* cf-test
purpose = "Pass a zero shape to the replacement"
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
  int count = 0;
  auto r = sync_wait(schedule(get_parallel_scheduler()) |
                     bulk_chunked(par, 0, [&](int, int) { ++count; }));
  return r && Backend::kind == 1 && Backend::n == 0 && !count ? 42 : 1;
}
