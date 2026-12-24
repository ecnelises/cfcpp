/* cf-test
purpose = "Deliver a saved error as part of successful scheduling."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.continues.on"]
mode = "run"
result = 42
years = [26]
*/
#include "delivery_source.hpp"
constexpr auto snd = continues_on(just_error(2), Sch<V>{40});
static_assert(Scheduled<set_error_t, decltype(snd)>);
static_assert(get_completion_scheduler<set_error_t>(get_env(snd), env<>{}).id ==
              40);
static_assert(std::same_as<decltype(get_completion_domain<set_error_t>(
                               get_env(snd), env<>{})),
                           Success>);
int main() { return 42; }
