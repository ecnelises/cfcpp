/* cf-test
purpose = "Retain a value scheduler when packaging completions."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.into.variant"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd = into_variant(Source<V, X>{});
static_assert(Scheduled<set_value_t, decltype(snd)>);
static_assert(get_completion_scheduler<set_value_t>(get_env(snd), env<>{}).id ==
              40);
static_assert(std::same_as<decltype(get_completion_domain<set_value_t>(
                               get_env(snd), env<>{})),
                           A>);
int main() { return 42; }
