/* cf-test
purpose = "Map a throwing bulk function to its input value domain."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.bulk"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd = bulk(Source<V>{}, seq, 3, [](int, int &) {});
static_assert(Scheduled<set_error_t, decltype(snd)>);
static_assert(get_completion_scheduler<set_error_t>(get_env(snd), env<>{}).id ==
              40);
static_assert(std::same_as<decltype(get_completion_domain<set_error_t>(
                               get_env(snd), env<>{})),
                           A>);
int main() { return 42; }
