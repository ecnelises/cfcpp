/* cf-test
purpose = "Keep the original error channel for a nonthrowing continuation."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd = then(Source<V, X>{}, [](int) noexcept { return 42; });
static_assert(Scheduled<set_error_t, decltype(snd)>);
static_assert(get_completion_scheduler<set_error_t>(get_env(snd), env<>{}).id ==
              41);
static_assert(std::same_as<decltype(get_completion_domain<set_error_t>(
                               get_env(snd), env<>{})),
                           B>);
int main() { return 42; }
