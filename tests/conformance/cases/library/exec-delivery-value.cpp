/* cf-test
purpose = "Report a transferred value on the delivery scheduler."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.continues.on"]
mode = "run"
result = 42
years = [26]
*/
#include "delivery_source.hpp"
constexpr auto snd = continues_on(just(1), Sch<V>{40});
static_assert(Scheduled<set_value_t, decltype(snd)>);
static_assert(get_completion_scheduler<set_value_t>(get_env(snd), env<>{}).id ==
              40);
static_assert(std::same_as<decltype(get_completion_domain<set_value_t>(
                               get_env(snd), env<>{})),
                           Success>);
int main() { return 42; }
