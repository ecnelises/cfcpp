/* cf-test
purpose = "Wake multiple waiting join operations on their start scheduler"
clauses = ["exec.simple.counting.mem", "exec.counting.scopes.general"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct R {
  using receiver_concept = receiver_tag;
  int *n;
  run_loop *loop;
  auto get_env() const noexcept {
    return prop{get_start_scheduler, loop->get_scheduler()};
  }
  void set_value() && noexcept { *n += 21; }
};
int main() {
  int n = 0;
  simple_counting_scope scope;
  auto t = scope.get_token();
  auto a = t.try_associate();
  run_loop l;
  auto x = connect(scope.join(), R{&n, &l});
  auto y = connect(scope.join(), R{&n, &l});
  start(x);
  start(y);
  auto b = a.try_associate();
  if (!b)
    return 2;
  a = {};
  scope.close();
  if (t.try_associate())
    return 3;
  b = {};
  if (n != 0)
    return 1;
  l.finish();
  l.run();
  return n;
}
