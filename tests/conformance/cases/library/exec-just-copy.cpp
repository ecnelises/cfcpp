/* cf-test
purpose = "Connect the same lvalue sender to two independent operations"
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
int main() {
  int a, b;
  auto s = just(21);
  auto op = connect(s, R{&a});
  auto op2 = connect(s, R{&b});
  start(op);
  start(op2);
  return a + b;
}
