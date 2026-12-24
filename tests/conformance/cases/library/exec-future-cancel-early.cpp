/* cf-test
purpose = "Cancel the future before registering the consumer"
clauses = ["exec.spawn.future"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <stop_token>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct Receiver {
  using receiver_concept = receiver_tag;
  std::inplace_stop_token token;
  int *n;
  auto get_env() const noexcept { return prop{std::get_stop_token, token}; }
  void set_value(int x) && noexcept { *n = x; }
  void set_stopped() && noexcept { *n = 42; }
};
int main() {
  simple_counting_scope s;
  std::inplace_stop_source stop;
  run_loop l;
  int n = 0;
  auto f = spawn_future(schedule(l.get_scheduler()) |
                            then([]() noexcept { return 1; }),
                        s.get_token());
  stop.request_stop();
  auto op = connect(std::move(f), Receiver{stop.get_token(), &n});
  start(op);
  if (n != 42)
    return 1;
  l.finish();
  l.run();
  sync_wait(s.join());
  return n;
}
