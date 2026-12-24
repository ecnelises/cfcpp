/* cf-test
purpose = "Execute each element of a nonuniform range exactly once"
clauses = ["exec.parschedrepl.psb", "exec.bulk"]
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
  int a[14] = {};
  auto s = schedule(get_parallel_scheduler()) |
           bulk_unchunked(par, 14, [&](int i) { a[i] += 3; });
  auto r = sync_wait(s);
  int sum = 0;
  for (int i : a)
    sum += i;
  return r ? sum : 0;
}
