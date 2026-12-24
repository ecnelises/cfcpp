/* cf-test
purpose = "Accept disjoint chunks in backend order"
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
  int count = 0, n = 0;
  auto r = sync_wait(schedule(get_parallel_scheduler()) |
                     bulk_chunked(par_unseq, 7, [&](int b, int e) {
                       ++count;
                       n += (e - b) * 6;
                     }));
  return r && Backend::kind == 1 && Backend::n == 7 && count == 2 ? n : 1;
}
