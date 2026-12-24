/* cf-test
purpose = "Combine child and scheduling stop domains."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.continues.on"]
mode = "run"
result = 42
years = [26]
*/
#include "delivery_source.hpp"
constexpr auto snd = continues_on(just_stopped(), Sch<V, Z>{40});
static_assert(!Scheduled<set_stopped_t, decltype(snd)>);

static_assert(std::same_as<decltype(get_completion_domain<set_stopped_t>(
                               get_env(snd), env<>{})),
                           indeterminate_domain<Success, Stopped>>);
int main() { return 42; }
