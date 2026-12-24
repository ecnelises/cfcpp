/* cf-test
purpose = "Resolve a scheduler query for the requested channel"
clauses = ["exec.get.compl.sched"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <type_traits>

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
constexpr auto e = prop{get_completion_scheduler<set_value_t>, Sch{42}};
static_assert(get_completion_scheduler<set_value_t>(e).id == 42);
static_assert(
    !std::is_invocable_v<get_completion_scheduler_t<set_error_t>, decltype(e)>);
int main() { return 42; }
