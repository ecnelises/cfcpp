/* cf-test
purpose = "Combine forwarded errors with a callback exception."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd = then(Source<V, X>{}, [](int) { return 42; });
static_assert(!Scheduled<set_error_t, decltype(snd)>);

static_assert(std::same_as<decltype(get_completion_domain<set_error_t>(
                               get_env(snd), env<>{})),
                           indeterminate_domain<A, B>>);
int main() { return 42; }
