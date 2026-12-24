/* cf-test
purpose = "Complete repeated joins of an empty scope inline"
clauses = ["exec.scope.counting"]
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
  counting_scope scope;
  run_loop l;
  auto x = connect(scope.join(), R{&n, &l});
  start(x);
  auto y = connect(scope.join(), R{&n, &l});
  start(y);
  return n;
}
