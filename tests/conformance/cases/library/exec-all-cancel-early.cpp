/* cf-test
purpose = "Propagate cancellation requested before startup"
clauses = ["exec.when.all", "exec.get.stop.token"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <stop_token>

namespace ex = std::execution;
using namespace ex;
struct Receiver {
  using receiver_concept = receiver_tag;
  std::inplace_stop_token token;
  int *value;
  auto get_env() const noexcept { return prop{std::get_stop_token, token}; }
  void set_value() && noexcept { *value = 1; }
  void set_stopped() && noexcept { *value = 42; }
};
int main() {
  int n = 0;
  run_loop l;
  std::inplace_stop_source stop;
  stop.request_stop();
  auto op = connect(when_all(schedule(l.get_scheduler()), just()),
                    Receiver{stop.get_token(), &n});
  start(op);
  l.finish();
  l.run();
  return n;
}
