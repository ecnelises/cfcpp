/* cf-test
purpose = "Start a user-defined operation state"
clauses = ["exec.opstate.start"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
struct Op {
  using operation_state_concept = ex::operation_state_tag;
  int n;
  void start() noexcept { n = 42; }
};
static_assert(ex::operation_state<Op>);
static_assert(!ex::operation_state<Op &>);
int main() {
  Op op{};
  ex::start(op);
  return op.n;
}
