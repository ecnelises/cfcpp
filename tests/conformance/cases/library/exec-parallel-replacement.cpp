/* cf-test
purpose = "Associate each scheduler with the returned replacement"
clauses = ["exec.parschedrepl.query", "exec.parschedrepl.recvproxy"]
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
  auto a = get_parallel_scheduler(), b = get_parallel_scheduler();
  auto r = sync_wait(schedule(a));
  return a != b && r && Backend::calls == 1 && Backend::query ? 42 : 1;
}
