/* cf-test
purpose = "Propagate the stopped resource through multiple continuations."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd =
    then(upon_stopped(Source<Z>{}, []() noexcept { return 42; }),
         [](int i) noexcept { return i; });
static_assert(Scheduled<set_value_t, decltype(snd)>);
static_assert(get_completion_scheduler<set_value_t>(get_env(snd), env<>{}).id ==
              42);
static_assert(std::same_as<decltype(get_completion_domain<set_value_t>(
                               get_env(snd), env<>{})),
                           C>);
int main() { return 42; }
