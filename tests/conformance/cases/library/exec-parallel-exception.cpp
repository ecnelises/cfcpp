/* cf-test
purpose = "Capture a worker exception for the waiting thread"
clauses = ["exec.par.scheduler", "exec.bulk"]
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
  auto s = schedule(get_parallel_scheduler()) | bulk(par, 8, [](int i) {
             if (i == 5)
               throw 42;
           });
  try {
    sync_wait(s);
  } catch (int n) {
    return n;
  }
  return 1;
}
