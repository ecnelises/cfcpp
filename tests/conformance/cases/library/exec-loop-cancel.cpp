/* cf-test
purpose = "Test cancellation when dequeuing a scheduled operation"
clauses = ["exec.run.loop.types", "exec.get.stop.token"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <stop_token>

namespace ex = std::execution;
using namespace ex;
struct T {
  using receiver_concept = receiver_tag;
  int *p;
  std::inplace_stop_token token;
  auto get_env() const noexcept { return prop{std::get_stop_token, token}; }
  void set_value() && noexcept { *p = 1; }
  void set_stopped() && noexcept { *p = 42; }
};
int main() {
  int n = 0;
  std::inplace_stop_source source;
  run_loop loop;
  auto s = schedule(loop.get_scheduler());
  auto a = connect(s, T{&n, source.get_token()});
  start(a);
  source.request_stop();
  loop.finish();
  loop.run();
  return n;
}
