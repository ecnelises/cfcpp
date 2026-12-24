/* cf-test
purpose = "Join variant storage and forwarded error domains."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.into.variant"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd = into_variant(Source<set_value_t(Throwing), X>{});
static_assert(!Scheduled<set_error_t, decltype(snd)>);

static_assert(std::same_as<decltype(get_completion_domain<set_error_t>(
                               get_env(snd), env<>{})),
                           indeterminate_domain<A, B>>);
int main() { return 42; }
