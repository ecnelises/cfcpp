/* cf-test
purpose = "Omit the value domain when only stopped can complete."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd = then(Source<Z>{}, [](int) noexcept { return 42; });
static_assert(!Scheduled<set_value_t, decltype(snd)>);

static_assert(!Domain<set_value_t, decltype(snd)>);
int main() { return 42; }
