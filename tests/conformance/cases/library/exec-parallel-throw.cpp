/* cf-test
purpose = "Propagate a callback failure under the unsequenced policy"
clauses = ["exec.par.scheduler", "exec.bulk"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "parallel_backend.hpp"
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s =
      schedule(get_parallel_scheduler()) | bulk_unchunked(unseq, 4, [](int i) {
        if (i == 2)
          throw 42;
      });
  try {
    sync_wait(std::move(s));
  } catch (int n) {
    return n;
  }
  return 1;
}
