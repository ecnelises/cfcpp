/* cf-test
purpose = "Retain the stopped resource of a bulk input."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.bulk"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd = bulk(Source<V, Z>{}, seq, 3, [](int, int &) noexcept {});
static_assert(Scheduled<set_stopped_t, decltype(snd)>);
static_assert(
    get_completion_scheduler<set_stopped_t>(get_env(snd), env<>{}).id == 42);
static_assert(std::same_as<decltype(get_completion_domain<set_stopped_t>(
                               get_env(snd), env<>{})),
                           C>);
int main() { return 42; }
