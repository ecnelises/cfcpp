/* cf-test
purpose = "Retain the stopped resource when packaging completions."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.into.variant"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd = into_variant(Source<X, Z>{});
static_assert(Scheduled<set_stopped_t, decltype(snd)>);
static_assert(
    get_completion_scheduler<set_stopped_t>(get_env(snd), env<>{}).id == 42);
static_assert(std::same_as<decltype(get_completion_domain<set_stopped_t>(
                               get_env(snd), env<>{})),
                           C>);
int main() { return 42; }
