/* cf-test
purpose = "Query the receiver environment when starting the operation"
clauses = ["exec.read.env"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct R {
  using receiver_concept = receiver_tag;
  int *p;
  constexpr void set_value() && noexcept { *p = 42; }
  constexpr void set_value(int x) && noexcept { *p = x; }
  constexpr void set_value(int a, int b) && noexcept { *p = a + b; }
  constexpr void set_error(int x) && noexcept { *p = x; }
  constexpr void set_stopped() && noexcept { *p = 42; }
};
struct Q {
  constexpr int operator()(const auto &) const noexcept { return 42; }
};
int main() {
  int n;
  auto s = read_env(Q{});
  static_assert(dependent_sender<decltype(s)>);
  auto op = connect(s, R{&n});
  start(op);
  return n;
}
