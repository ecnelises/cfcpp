/* cf-test
purpose = "Combine child errors with a failed scheduling operation."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.continues.on"]
mode = "run"
result = 42
years = [26]
*/
#include "delivery_source.hpp"
constexpr auto snd = continues_on(just_error(2), Sch<V, X>{40});
static_assert(!Scheduled<set_error_t, decltype(snd)>);

static_assert(std::same_as<decltype(get_completion_domain<set_error_t>(
                               get_env(snd), env<>{})),
                           indeterminate_domain<Success, Failed>>);
int main() { return 42; }
