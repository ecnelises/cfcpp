/* cf-test
purpose = "Forward a backend failure during unchunked work"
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
  Backend::mode = 4;
  try {
    sync_wait(schedule(get_parallel_scheduler()) |
              bulk_unchunked(par, 4, [](int) noexcept {}));
  } catch (int n) {
    return n;
  }
  return 1;
}
