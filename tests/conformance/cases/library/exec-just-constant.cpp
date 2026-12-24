/* cf-test
purpose = "Instantiate and run a synchronous operation in a constant expression"
clauses = ["exec.just", "exec.connect"]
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
constexpr int f() {
  int n = 0;
  auto op = connect(just(42), R{&n});
  start(op);
  return n;
}
static_assert(f() == 42);
int main() { return 42; }
