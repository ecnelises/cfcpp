/* cf-test
purpose = "Forward a scope stop request while the receiver token remains live"
clauses = ["exec.scope.counting", "exec.stop.when"]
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
  counting_scope s;
  std::inplace_stop_source source;
  run_loop l;
  int n = 0;
  auto op = connect(s.get_token().wrap(schedule(l.get_scheduler())),
                    Receiver{source.get_token(), &n});
  start(op);
  s.request_stop();
  l.finish();
  l.run();
  return n;
}
