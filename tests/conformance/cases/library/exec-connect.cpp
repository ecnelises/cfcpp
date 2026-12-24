/* cf-test
purpose = "Connect a user-defined sender and receiver to an operation state"
clauses = ["exec.connect", "exec.opstate.start"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
struct R {
  using receiver_concept = receiver_tag;
  int *ptr;
  void set_value(int x) && noexcept { *ptr = x; }
};
struct Op {
  using operation_state_concept = operation_state_tag;
  R r;
  int x;
  void start() noexcept { ex::set_value(std::move(r), x); }
};
struct S {
  using sender_concept = sender_tag;
  int x;
  template <class Self> static consteval auto get_completion_signatures() {
    return completion_signatures<set_value_t(int)>{};
  }
  Op connect(R r) const noexcept { return {r, x}; }
};
static_assert(ex::receiver<R>);
static_assert(ex::operation_state<Op>);
static_assert(std::same_as<connect_result_t<S, R>, Op>);
int main() {
  int x = 0;
  auto op = connect(S{42}, R{&x});
  start(op);
  return x;
}
