/* cf-test
purpose = "Combine stopped recovery and forwarded value domains."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd =
    upon_stopped(Source<V, X, Z>{}, []() noexcept { return 42; });
static_assert(!Scheduled<set_value_t, decltype(snd)>);

static_assert(std::same_as<decltype(get_completion_domain<set_value_t>(
                               get_env(snd), env<>{})),
                           indeterminate_domain<A, C>>);
int main() { return 42; }
