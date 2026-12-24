/* cf-test
purpose = "Skip bulk submission on an error from the predecessor"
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
  Backend::mode = 1;
  try {
    sync_wait(schedule(get_parallel_scheduler()) |
              bulk(par, 4, [](int) noexcept {}));
  } catch (int n) {
    return Backend::kind == 0 ? n : 0;
  }
  return 1;
}
