/* cf-test
purpose = "Cancel an unconsumed future in a simple scope"
clauses = ["exec.spawn.future"]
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
  simple_counting_scope s;
  run_loop l;
  int n = 0;
  {
    auto f = spawn_future(schedule(l.get_scheduler()) |
                              then([&]() noexcept { ++n; }),
                          s.get_token());
  }
  l.finish();
  l.run();
  sync_wait(s.join());
  return n == 0 ? 42 : 0;
}
