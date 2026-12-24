/* cf-test
purpose = "Cancel a queued operation by dropping the future"
clauses = ["exec.spawn.future", "exec.scope.counting"]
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
  counting_scope s;
  run_loop l;
  int n = 0;
  {
    auto f = spawn_future(schedule(l.get_scheduler()) | then([&]() noexcept {
                            n = 1;
                            return 3;
                          }),
                          s.get_token());
  }
  l.finish();
  l.run();
  return sync_wait(s.join()) && !n ? 42 : 0;
}
