/* cf-test
purpose = "Obtain a scheduler from the receiver environment"
clauses = ["exec.get.scheduler", "exec.get.domain"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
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
constexpr auto e = prop{get_scheduler, Sch{42}};
static_assert(get_scheduler(e).id == 42);
static_assert(std::same_as<decltype(get_domain(e)), default_domain>);
int main() { return 42; }
