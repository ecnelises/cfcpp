/* cf-test
purpose = "Forward cancellation through the scheduling proxy"
clauses = ["exec.parschedrepl.psb"]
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
  Backend::mode = 2;
  return sync_wait(schedule(get_parallel_scheduler())) ? 1 : 42;
}
