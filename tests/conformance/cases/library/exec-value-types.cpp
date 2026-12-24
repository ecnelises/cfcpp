/* cf-test
purpose = "Project value tuples and detect the absence of stopped completion"
clauses = ["exec.getcomplsigs", "exec.snd.concepts"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>
#include <tuple>
#include <utility>
#include <variant>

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
static_assert(std::same_as<value_types_of_t<S>, std::variant<std::tuple<int>>>);
static_assert(!sends_stopped<S>);
int main() { return 42; }
