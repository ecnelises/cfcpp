/* cf-test
purpose = "Keep an eager operation alive while it is queued"
clauses = ["exec.spawn", "exec.run.loop.members"]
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
  simple_counting_scope s;
  run_loop l;
  spawn(schedule(l.get_scheduler()) | then([&]() noexcept { x = 42; }),
        s.get_token());
  if (x)
    return 1;
  l.finish();
  l.run();
  sync_wait(s.join());
  return x;
}
