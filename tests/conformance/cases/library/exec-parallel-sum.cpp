/* cf-test
purpose = "Reduce indices from the pool with an atomic counter"
clauses = ["exec.par.scheduler", "exec.bulk"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <atomic>
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  std::atomic<int> sum{0};
  auto s = schedule(get_parallel_scheduler()) |
           bulk(par, 7, [&](int i) { sum += i * 2; });
  auto r = sync_wait(s);
  return r ? sum.load() : 0;
}
