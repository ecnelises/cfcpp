/* cf-test
purpose = "Forward cancellation to a queued operation"
clauses = ["exec.spawn", "exec.scope.counting"]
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
  int x = 0;
  counting_scope s;
  run_loop loop;
  spawn(schedule(loop.get_scheduler()) | then([&]() noexcept { x = 1; }),
        s.get_token());
  s.request_stop();
  loop.finish();
  loop.run();
  return sync_wait(s.join()) && x == 0 ? 42 : 0;
}
