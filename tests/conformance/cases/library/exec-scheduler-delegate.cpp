/* cf-test
purpose = "Follow delegation to the final completion scheduler"
clauses = ["exec.get.compl.sched"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct S {
  using sender_concept = sender_tag;
};
struct Sch {
  using scheduler_concept = scheduler_tag;
  int id;
  S schedule() const noexcept { return {}; }
  constexpr bool operator==(const Sch &o) const noexcept { return id == o.id; }
  constexpr auto query(get_forward_progress_guarantee_t) const noexcept {
    return forward_progress_guarantee::concurrent;
  }
};
struct Tagged : Sch {
  constexpr Sch query(get_completion_scheduler_t<set_value_t>) const noexcept {
    return Sch{42};
  }
};
struct Attr {
  constexpr Tagged
  query(get_completion_scheduler_t<set_value_t>) const noexcept {
    return Tagged{{1}};
  }
};
static_assert(get_completion_scheduler<set_value_t>(Attr{}).id == 42);
int main() { return 42; }
