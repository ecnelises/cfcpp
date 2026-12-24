/* cf-test
purpose = "Prefer an error over an earlier stopped completion"
clauses = ["exec.when.all"]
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
  auto op = connect(when_all(just_stopped(), just_error(42)), R{&n});
  start(op);
  return n;
}
