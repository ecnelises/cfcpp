/* cf-test
purpose = "Route bulk through the chunked replacement"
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
                     bulk(par, 7, [&](int i) { n += i * 2; }));
  return r && Backend::kind == 1 && Backend::n == 7 ? n : 0;
}
