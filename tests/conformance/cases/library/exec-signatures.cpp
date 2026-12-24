/* cf-test
purpose = "Obtain a custom sender signature in an environment"
clauses = ["exec.getcomplsigs", "exec.cmplsig"]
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
static_assert(sender_in<S, env<>>);
static_assert(std::same_as<completion_signatures_of_t<S, env<>>,
                           completion_signatures<set_value_t(int)>>);
int main() { return 42; }
