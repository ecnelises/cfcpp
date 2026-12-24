/* cf-test
purpose = "Use the error scheduler for a recovered value."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd = upon_error(Source<X>{}, [](int) noexcept { return 1; });
static_assert(Scheduled<set_value_t, decltype(snd)>);
static_assert(get_completion_scheduler<set_value_t>(get_env(snd), env<>{}).id ==
              41);
static_assert(std::same_as<decltype(get_completion_domain<set_value_t>(
                               get_env(snd), env<>{})),
                           B>);
int main() { return 42; }
