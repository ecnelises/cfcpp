/* cf-test
purpose = "Run an inline completion with cancellation masked"
clauses = ["exec.unstoppable"]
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
int main() {
  int n = 0;
  auto op = connect(just(42) | unstoppable, R{&n});
  start(op);
  return n;
}
