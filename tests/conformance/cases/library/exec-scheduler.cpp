/* cf-test
purpose = "Check the scheduler concept and forward progress query"
clauses = ["exec.sched", "exec.get.fwd.progress"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
struct S {
  using sender_concept = ex::sender_tag;
};
struct Sch {
  using scheduler_concept = ex::scheduler_tag;
  S schedule() const noexcept { return {}; }
  bool operator==(const Sch &) const noexcept { return true; }
  constexpr auto query(ex::get_forward_progress_guarantee_t) const noexcept {
    return ex::forward_progress_guarantee::parallel;
  }
};
static_assert(ex::scheduler<Sch>);
static_assert(std::same_as<ex::schedule_result_t<Sch>, S>);
static_assert(ex::get_forward_progress_guarantee(Sch{}) ==
              ex::forward_progress_guarantee::parallel);
int main() { return 42; }
