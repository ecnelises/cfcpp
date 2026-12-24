/* cf-test
purpose = "Hold up join while the associated sender remains alive"
clauses = ["exec.associate", "exec.counting.scopes.general"]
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
  run_loop l;
  auto wait = connect(scope.join(), R{&n, &l});
  {
    auto a = just(42) | associate(scope.get_token());
    start(wait);
    if (n)
      return 1;
  }
  l.finish();
  l.run();
  return 2 * n;
}
